'use strict';

(() => {
    const connect = document.getElementById('connect-steam-controller');
    const status = document.getElementById('controller-status');
    const steamStatus = document.getElementById('steam-controller-status');
    const steamProducts = [0x1302, 0x1303, 0x1304];
    const stateReports = [0x42, 0x45, 0x47];
    // Triton report layout and desktop-mode command from SDL (zlib license).
    // https://github.com/libsdl-org/SDL/blob/release-3.4.22/src/joystick/hidapi/SDL_hidapi_steam_triton.c
    // Masks in the browser's standard gamepad button order. Triggers are analog.
    const buttonMasks = [
        0x0001, 0x0002, 0x0004, 0x0008, 0x80000, 0x0200, 0, 0,
        0x4000, 0x0040, 0x8000, 0x0020, 0x2000, 0x0400, 0x1000, 0x0800, 0x10000,
    ];
    const hid = navigator.hid;
    const nativeGamepads = navigator.getGamepads?.bind(navigator);
    connect.hidden = !hid || !nativeGamepads;

    const devices = new Set();
    const opening = new Set();
    let activeDevice;
    let waitingTimer;
    let modeTimer;
    let configuringMode = false;
    let steamPad;
    let lastReport = -Infinity;

    function gamepads() {
        try {
            return Array.from(nativeGamepads?.() ?? []);
        } catch {
            return [];
        }
    }

    function notifyGamepad(type, pad) {
        // GamepadEvent's constructor requires a browser-created Gamepad.
        // Emscripten reads the gamepad property from the dispatched event.
        const event = new Event(type);
        Object.defineProperty(event, 'gamepad', {value: pad});
        window.dispatchEvent(event);
    }

    function button(value) {
        return {value, pressed: value > 0.5, touched: value > 0};
    }

    function neutralize(pad) {
        pad.axes.fill(0);
        pad.buttons = buttonMasks.map(() => button(0));
        pad.timestamp = performance.now();
    }

    function disconnectPad(message) {
        lastReport = -Infinity;
        activeDevice = undefined;
        if (steamPad) {
            const pad = steamPad;
            steamPad = undefined;
            neutralize(pad);
            pad.connected = false;
            notifyGamepad('gamepaddisconnected', pad);
        }
        steamStatus.textContent = message;
    }

    function onSteamReport({device, reportId, data}) {
        if (activeDevice && device !== activeDevice && performance.now() - lastReport < 500) return;
        if ((reportId === 0x46 || reportId === 0x79) && data.byteLength && data.getUint8(0) === 1) {
            disconnectPad('Steam Controller 2 asleep or disconnected from the puck.');
            return;
        }
        // SDL's Triton state reports share these offsets. WebHID supplies
        // the report ID separately, so byte 0 here is the sequence number.
        if (!stateReports.includes(reportId) || data.byteLength < 17 || document.hidden || !document.hasFocus()) return;
        const bits = data.getUint32(1, true);
        const buttons = buttonMasks.map(mask => button(Number(Boolean(bits & mask))));
        buttons[6] = button(Math.max(0, data.getInt16(5, true)) / 32767);
        buttons[7] = button(Math.max(0, data.getInt16(7, true)) / 32767);
        const axis = (offset, direction) => Math.max(-1, Math.min(1, direction * data.getInt16(offset, true) / 32767));
        const axes = [axis(9, 1), axis(11, -1), axis(13, 1), axis(15, -1)];
        const firstReport = !steamPad;
        if (firstReport) {
            // Append beyond the browser's reserved slots, including its empty slots.
            steamPad = {id: 'Steam Controller 2', index: gamepads().length, mapping: 'standard', connected: true};
        }
        steamPad.axes = axes;
        steamPad.buttons = buttons;
        steamPad.timestamp = lastReport = performance.now();
        activeDevice = device;
        if (firstReport) {
            steamStatus.textContent = 'Steam Controller 2 active.';
            notifyGamepad('gamepadconnected', steamPad);
        }
    }

    async function useGamepadMode() {
        if (configuringMode || document.hidden || !document.hasFocus()) return;
        // SDL's temporary LIZARD_MODE_OFF setting, with the HID report ID
        // supplied separately. The controller restores desktop mode on timeout.
        const settings = new Uint8Array(63);
        settings.set([0x87, 0x03, 0x09, 0x00, 0x00]);
        configuringMode = true;
        try {
            await Promise.allSettled([...devices].map(async device => {
                if (device.collections.some(collection => collection.usagePage === 0xff00 &&
                    collection.usage === 1 && collection.featureReports?.some(report => report.reportId === 1))) {
                    await device.sendFeatureReport(1, settings);
                }
            }));
        } finally {
            configuringMode = false;
        }
    }

    async function openSteamDevice(device) {
        if (device.vendorId !== 0x28de || !steamProducts.includes(device.productId) ||
            !device.collections.some(collection => collection.usagePage === 0xff00 && collection.usage === 1) ||
            devices.has(device) || opening.has(device)) return;

        opening.add(device);
        try {
            if (!device.opened) await device.open();
            if (!opening.has(device)) return;
            devices.add(device);
            device.addEventListener('inputreport', onSteamReport);
            connect.hidden = true;
            if (devices.size === 1) {
                steamStatus.textContent = 'Steam Controller 2 connected. Press a button to check input.';
                modeTimer = setInterval(useGamepadMode, 3000);
                waitingTimer = setTimeout(() => {
                    if (lastReport === -Infinity) {
                        steamStatus.textContent = 'No Steam Controller input. Wake the controller or try its USB cable.';
                    }
                }, 5000);
            }
            useGamepadMode();
        } finally {
            opening.delete(device);
        }
    }

    if (hid && nativeGamepads) {
        navigator.getGamepads = () => {
            const pads = gamepads();
            if (steamPad && !pads[steamPad.index]) pads[steamPad.index] = steamPad;
            return pads;
        };
        window.addEventListener('gamepadconnected', event => {
            if (steamPad && event.gamepad !== steamPad && event.gamepad.index === steamPad.index) {
                disconnectPad('Waiting for Steam Controller 2 input…');
            }
        }, true);
        const releaseInput = () => { if (steamPad) neutralize(steamPad); };
        window.addEventListener('blur', releaseInput);
        document.addEventListener('visibilitychange', () => {
            if (document.hidden) releaseInput();
        });
        window.addEventListener('focus', useGamepadMode);
        hid.addEventListener('connect', event => {
            openSteamDevice(event.device).catch(() => {
                if (!devices.size) steamStatus.textContent = 'Could not reconnect the Steam Controller 2.';
            });
        });
        hid.addEventListener('disconnect', event => {
            opening.delete(event.device);
            if (!devices.delete(event.device)) return;
            event.device.removeEventListener('inputreport', onSteamReport);
            if (event.device === activeDevice) disconnectPad('Steam Controller 2 disconnected.');
            if (!devices.size) {
                clearInterval(modeTimer);
                clearTimeout(waitingTimer);
                connect.hidden = false;
                steamStatus.textContent = 'Steam Controller 2 disconnected.';
            }
        });
        hid.getDevices().then(approved => Promise.allSettled(approved.map(openSteamDevice))).catch(() => {});
        connect.addEventListener('click', async () => {
            connect.disabled = true;
            try {
                const selected = await hid.requestDevice({
                    filters: steamProducts.map(productId => ({vendorId: 0x28de, productId, usagePage: 0xff00})),
                });
                if (!selected.length) return;
                const approved = new Set([...selected, ...await hid.getDevices()]);
                await Promise.allSettled([...approved].map(openSteamDevice));
                if (!devices.size) {
                    steamStatus.textContent = 'Could not open a controller input interface.';
                }
            } catch (error) {
                steamStatus.textContent = 'Could not open Steam Controller 2: ' + error.message;
            } finally {
                connect.disabled = false;
            }
        });
    }

    function poll() {
        if (steamPad && performance.now() - lastReport >= 500) {
            disconnectPad('Waiting for Steam Controller 2 input…');
        }
        if (document.hasFocus() && !document.hidden) {
            const pads = gamepads().filter(pad => pad?.connected);
            const pad = pads.find(candidate => candidate.mapping === 'standard');
            const label = pad ? 'Controller ready: ' + (pad.id || 'Standard gamepad')
                : pads.length ? 'Controller detected without a standard button layout.'
                : steamPad ? '' : 'Press a button on your gamepad to check the connection.';
            if (status.textContent !== label) status.textContent = label;
        }
        requestAnimationFrame(poll);
    }
    requestAnimationFrame(poll);
})();
