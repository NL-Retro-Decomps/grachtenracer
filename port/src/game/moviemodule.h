#ifndef MOVIEMODULE_H
#define MOVIEMODULE_H

#include "module.h"
#include "screens.h"

// The port's version of src/game/moviemodule.h. It has no videos, so it does what the
// original does when its settings say to skip them: it is over at once.
class CMovieModule : public CModule {
public:
    CMovieModule(const char*) {}
    void Open() {}
    void Close() {}
    int Update() { return CHOICE_MOVIE_DONE; }
};

#endif // MOVIEMODULE_H
