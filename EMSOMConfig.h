#ifndef __EMSOMCONFIG_H__
#define __EMSOMCONFIG_H__

#include "emserror.h"
#include "AOBJBASE.h"

class CEMSOrbitManagerConfig : public CApiObjBase
{
public:
    static CEMSOrbitManagerConfig * GetConfig();

    ULONG AddRef();
    ULONG Release();
    void Reset();

    ULONG	GetLutID(){ return m_ulLutID; };
    double	GetClockCheckTime()		{ return m_dClockCheckTime; };
    double	GetClockCheckEpemeris()	{ return m_dClockCheckEphemeris; };
    float	GetTimeZoneBias(){ return m_fTimeZoneBias; };

private:
    CEMSOrbitManagerConfig();
    ~CEMSOrbitManagerConfig();

    void _CleanUp();
	EMS_RESULT _GetClockParams();

    ULONG               m_ulLutID;
    double              m_dClockCheckTime;
    double              m_dClockCheckEphemeris;
    float               m_fTimeZoneBias;
};

#endif