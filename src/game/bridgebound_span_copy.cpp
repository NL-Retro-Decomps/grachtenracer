#include "bridgebounds.h"

// Keeps the compiler\x27s copy constructor of CBridgeSpan (0x00436290) in the
// build; the bridge loader (0x00433b70, not decompiled yet) calls it out of
// line when it swaps two spans. Inlining at depth 5 gives the exe\x27s mix: the
// vector and quad copies inline, the 8-byte CBridgeQuadVector copy is a call
// to 0x0043ad50. Delete this with the other holders once the loader is
// decompiled. name guessed
#pragma inline_depth(5)
void FUN_span_copy_holder(CBridgeSpan* p_copy, const CBridgeSpan& p_other) // name guessed
{
#pragma inline_depth(0)
    new (p_copy) CBridgeSpan(p_other);
#pragma inline_depth(5)
}
