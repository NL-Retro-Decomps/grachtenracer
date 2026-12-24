# The Grachten Racer decomp website. Deployed by the infra repo from a pinned git ref.
#   docker build --target test .   runs the tests
#   docker build --target app .    builds the site without the Play page
#   docker build --build-context port=../port --build-context src=../src .
#                                  builds the site with it, from port/ and src/
FROM python:3.13-slim AS base
ENV PYTHONDONTWRITEBYTECODE=1 PYTHONUNBUFFERED=1 PIP_NO_CACHE_DIR=1 PIP_DISABLE_PIP_VERSION_CHECK=1
WORKDIR /app
COPY requirements.txt .
RUN pip install -r requirements.txt
COPY grachtenweb ./grachtenweb

FROM base AS test
COPY requirements-dev.txt .
RUN pip install -r requirements-dev.txt
COPY tests ./tests
RUN python -m pytest -q -p no:cacheprovider tests

FROM base AS app
RUN useradd --uid 10001 --no-create-home --shell /usr/sbin/nologin grachten \
 && mkdir -p /data/db /data/backup && chown 10001:10001 /data/db
USER 10001
ENV GRACHTENWEB_DATA=/data
VOLUME /data
EXPOSE 8000
HEALTHCHECK --interval=30s --timeout=5s --start-period=10s \
  CMD ["python", "-c", "import urllib.request,sys; sys.exit(0 if urllib.request.urlopen('http://127.0.0.1:8000/healthz', timeout=4).status == 200 else 1)"]
CMD ["python", "-m", "grachtenweb", "serve"]

# Emscripten 7.0.5, the same as in .github/workflows/port.yml
FROM emscripten/emsdk@sha256:b65cf3fb6a6737d45401458342164e1e5a1f20b5917bc4dc6c445bae6a0f10c1 AS game
COPY --from=port . /repo/port
COPY --from=src . /repo/src
RUN emcmake cmake -S /repo/port -B /build -DCMAKE_BUILD_TYPE=Release \
 && cmake --build /build -j 4 --target grachtenracer

FROM app AS site
COPY --from=game /build/site/cd.js /build/site/game.js /build/site/grachtenracer.js /build/site/grachtenracer.wasm \
     /build/site/savedgames.js /app/play/
ENV GRACHTENWEB_PLAY=/app/play
