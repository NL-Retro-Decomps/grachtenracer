#include "engine/mecontrol.h"
#include "engine/meutil.h"

#include <mbstring.h> // _mbsicmp

// The list of every model sat in a source file of its own in the exe: its
// constructor and destructor (0x0047cef0, 0x0047cf20) come right after the
// display config's file ends. names guessed

// GLOBAL: GRACHTEN 0x00522f90
std::vector<MERefPtr<MEModel> > g_models;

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
