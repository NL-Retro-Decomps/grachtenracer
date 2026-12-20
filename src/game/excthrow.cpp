// The game's deque throws length_error("deque<T> too long") when its block
// map is full (src/library/deque.h; the game's push_back is 0x004192c0 in
// mainmenu.obj). That throw puts the exception classes' inline members into
// the object that contains it: in the exe they sit in mainmenu.obj, right
// after the menu code, at 0x00419ab0-0x00419e1f (logic_error's what, _Doraise
// and copy constructor, length_error's _Doraise and copy constructor, and
// the destructors).
//
// Our build gets those members from the library instead, and the library's
// copies have a frame pointer and an EH cleanup the exe's do not have, so
// they pair but do not match (0x00419ac0, 0x00419cb0). This holder makes our
// compilation emit them from the headers; the linker folds the library's
// copies away and the claimed functions get the exe's code.
//
// The holder itself is never called: deque.h calls the library's _Xlen. A
// throw in game/mainmenu.cpp would put these members into mainmenu.obj, and
// reccmp then pairs neither guard initializer of that file (see
// docs/COMPILER.md), so the holder lives in a file of its own.

#include "library/newxstringerase.h"
#include <stdexcept>

void ExcthrowHolder() // name guessed
{
	throw std::length_error("deque<T> too long");
}