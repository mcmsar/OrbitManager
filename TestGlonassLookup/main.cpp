
#include <windows.h>

#include "glosatidlookup.h"

void main()
{
	HRESULT hr = CoInitialize(NULL);

	if( S_OK == hr )
	{
		{
			CEMSGloSatIDLookup lookup;
			lookup.Init( L"c:\\dev\\orbitmanager\\glonassmapping.xml");

			ULONG ulSatID = lookup.GetSatID( 5, 1 );
			
			ulSatID = lookup.GetSatID( -7, 22 );

			ulSatID = lookup.GetSatID( 12346 );
		}

		CoUninitialize();

	}


}