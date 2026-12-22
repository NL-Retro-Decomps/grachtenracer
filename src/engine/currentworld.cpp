#include "engine/mecontrol.h"

// GLOBAL: GRACHTEN 0x00522fa4
MEWorld* g_world; // name guessed

// The modules share a single reference. Keep the startup and exit pair
// together while they still manage that reference explicitly. name guessed
class MEWorldLifetime {
public:
    MEWorldLifetime() { g_world = NULL; }
    ~MEWorldLifetime() { MERelease(g_world); }
};

static MEWorldLifetime g_worldLifetime; // name guessed
