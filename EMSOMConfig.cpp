#include "EMSOMConfig.h"
#include "EMSEXCPT.h"
#include "iconfigmanager.h"
#include <stdio.h>
#include <stdlib.h>
#include "ccbootstrap.h"
#include "ClocksConfig.h"
#include "meosysclient.h"
#include "messages.h"
#include "convutility.h"

#define INIT_GUID
#include <initguid.h>
#include "ConfigManagerProxyClsid.h"

const wchar_t *c_wszKeyLutID = L"LutID";
const wchar_t *c_wszKeyTimeZone = L"TimeZone.Bias";
const wchar_t *c_wszKeyClockCheckTime = L"Clock.CheckTime";
const wchar_t *c_wszKeyClockCheckEphemeris = L"Clock.CheckEphemeris";

#define THROW_IF_FAILED(ComFunc)\
    FAILED(hr = ComFunc) ? throw CEMSException(__LINE__, __FILE__, hr ) : 0;

CEMSOrbitManagerConfig *m_Object = NULL;

CEMSOrbitManagerConfig * CEMSOrbitManagerConfig::GetConfig()
{
    if( NULL == m_Object )
    {
        m_Object = new CEMSOrbitManagerConfig();
        if( NULL == m_Object )
            THROW_NOMEMORY_EXCEPTION();
        return m_Object;
    }

    m_Object->AddRef();
    return m_Object;
}

ULONG CEMSOrbitManagerConfig::AddRef()
{
    return IncrRefCount();
}

ULONG CEMSOrbitManagerConfig::Release()
{
    if( 0 == DecrRefCount() )
    {
        delete m_Object;
        m_Object = NULL;
        return 0;
    }

    return GetRefCount();
}

CEMSOrbitManagerConfig::CEMSOrbitManagerConfig() : CApiObjBase("OrbitManager")
{
    Reset();
}

CEMSOrbitManagerConfig::~CEMSOrbitManagerConfig()
{
    _CleanUp();
}

void CEMSOrbitManagerConfig::_CleanUp()
{
}

EMS_RESULT CEMSOrbitManagerConfig::_GetClockParams()
{
	EMS_RESULT hr = EMS_OK;

	try
	{
		MEOSystemClient oMeoSys;
		EMSClocksConfig* pConfig = oMeoSys.getClocksConfig();
		if( pConfig )
		{
			m_fTimeZoneBias = float( pConfig->GetTimeZoneBias() * -60.0 );
			m_dClockCheckTime = pConfig->GetCheckTime();
			m_dClockCheckEphemeris = pConfig->GetCheckEphemeris();

			delete pConfig;
			pConfig = NULL;
		}
		else
		{
			hr = EMS_CM_NO_DATA;
		}
	}
	catch( ... )
	{
		hr = EMS_EXCEPTION;
	}

	return hr;
}

void CEMSOrbitManagerConfig::Reset()
{
    EMS_RESULT hr = EMS_OK;
    EMSVARITYPE configItem;
    IEMSConfigurationManager *lpConfig = NULL;
    int numValues = 1;

	if( CCBootstrap::IsMEOSystem() )
	{
		hr = ::CoCreateInstance( CLSID_EMSConfigProxy, 0, CLSCTX_ALL, IID_IEMSConfigurationManager, (LPVOID*)&lpConfig );
	}
	else
	{
	    hr = ::CoCreateInstance( CLSID_EMSConfigurationManager, 0, CLSCTX_ALL, IID_IEMSConfigurationManager, (LPVOID*)&lpConfig );
	}

    if( FAILED(hr) || NULL == lpConfig )
    {
		THROW_OBJECT_CREATE_EXCEPTION( hr, L"EMSConfigurationManager" );
    }

    _CleanUp();

    // get Lut ID
    THROW_IF_FAILED(lpConfig->Get( L"PRO", c_pwcsNoGroupID, c_wszKeyLutID, &configItem ));
    //m_ulLutID = configItem.uiVal;
	ULONG ulSystemId = configItem.uiVal;

	MEOSystemClient oMeoSys;
	string szLutId = oMeoSys.getMEOLUTConfig()->GetID();
	m_ulLutID = CEMSConversionUtil::ConvertToULong( szLutId.c_str() );

    //// get Time Zone
    //THROW_IF_FAILED(lpConfig->Get( L"PRO", c_pwcsNoGroupID, c_wszKeyTimeZone, &configItem ));
    //m_fTimeZoneBias = configItem.fVal * -60.0;

    //// get Clock check period
    //THROW_IF_FAILED(lpConfig->Get( L"PRO", c_pwcsNoGroupID, c_wszKeyClockCheckTime, &configItem ));
    //m_dClockCheckTime = configItem.dVal;

    //// get max clock difference
    //THROW_IF_FAILED(lpConfig->Get( L"PRO", c_pwcsNoGroupID, c_wszKeyClockCheckEphemeris, &configItem ));
    //m_dClockCheckEphemeris = configItem.dVal;

	hr = _GetClockParams();
	if ( hr != EMS_OK )
	{
		THROW_OBJECT_CREATE_EXCEPTION( hr, L"EMSConfigurationManager" );
	}

	lpConfig->Release();
	lpConfig = 0;
}
