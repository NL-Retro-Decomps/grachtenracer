#include "engine/mecontrol.h"
#include "engine/meutil.h"

#include <mbstring.h> // _mbsicmp

// The list of every model sat in a source file of its own in the exe: its
// constructor and destructor (0x0047cef0, 0x0047cf20) come right after the
// display config's file ends. names guessed

// GLOBAL: GRACHTEN 0x00522f90
std::vector<MERefPtr<MEModel> > g_models;

// GLOBAL: GRACHTEN 0x00522f88
char g_unk0x522f88; // name guessed

// Drops every model in the list and frees the list's buffer; the state
// byte keeps it from running twice. The original manually iterates and
// inlines Release() on each element's pointer, including the scalar
// deleting destructor's inlined null check. Registers: esi = iterator,
// edi = last, cl = flag byte. name guessed
// FUNCTION: GRACHTEN 0x0047cf20
void FUN_0047cf20() // name guessed
{
    char al = g_unk0x522f88;
    if ((al & 1) != 0) {
        return;
    }
    MERefPtr<MEModel>* first = *(MERefPtr<MEModel>**) ((char*) &g_models + 4); // _First
    MERefPtr<MEModel>* last  = *(MERefPtr<MEModel>**) ((char*) &g_models + 8); // _Last
    MERefPtr<MEModel>* end   = *(MERefPtr<MEModel>**) ((char*) &g_models + 12); // _End
    char cl = al;
    cl |= 1;
    g_unk0x522f88 = cl;
    if (first == last) {
        goto cleanup;
    }
    do {
        MEModel* p = first->m_ptr; // name guessed
        if (p) {
            if (--p->m_refCount == 0) { // inlined Release()
                // scalar deleting destructor's inlined null check:
                // test p, p / je skip
                if (!p) {}
                else {
                    delete p; // calls scalar deleting dtor with flag 1
                }
            }
        }
        first->m_ptr = 0; // zero the element
        ++first;
    } while (first != last);
cleanup:
    operator delete(*(void**) ((char*) &g_models + 4));
    *(void**) ((char*) &g_models + 4) = 0;
    *(void**) ((char*) &g_models + 8) = 0;
    *(void**) ((char*) &g_models + 12) = 0;
}

// Empties the model list. name guessed
// FUNCTION: GRACHTEN 0x0047cfa0
void FUN_0047cfa0()
{
    g_models.clear();
}

// Drops the models nothing but the list holds any more. name guessed
// FUNCTION: GRACHTEN 0x0047d020
void FUN_0047d020()
{
    for (int i = 0; i < (int) g_models.size(); i++) {
        if (g_models[i]->m_refCount == 1) {
            g_models.erase(g_models.begin() + i);
            i--;
        }
    }
}

// FUNCTION: GRACHTEN 0x0047d0d0
MEModel* MEFindModel(const CString& p_file)
{
    CString name = MEGetFileName(p_file); // name guessed
    for (std::vector<MERefPtr<MEModel> >::iterator it = g_models.begin(); it != g_models.end(); it++) {
        if (_mbsicmp((const unsigned char*) (LPCTSTR) name,
                    (const unsigned char*) (LPCTSTR) (*it)->GetFile()) == 0) {
            return *it;
        }
    }
    return NULL;
}
