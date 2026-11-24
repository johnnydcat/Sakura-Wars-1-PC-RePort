/* Stands in for the DirectShow base classes' <streams.h> (the DirectX 8.1 SDK's sample code, which no current SDK
   has): the movie player's own file needs only DirectShow's interfaces and the base classes' filter-list type. */
#ifndef PORT_COMPAT_STREAMS_H
#define PORT_COMPAT_STREAMS_H
#include <windows.h>
#include <dshow.h>
struct CFactoryTemplate {
    const WCHAR* m_Name;
    const CLSID* m_ClsID;
    void* m_lpfnNew;
    void* m_lpfnInit;
    const void* m_pAMovieReg;
};
#endif
