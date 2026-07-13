/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*
********************************************************************************/

// configClientDll.cpp : Defines the entry point for the DLL application.
//

#include <windows.h>

/* global */ HMODULE g_hDLLModule = 0;

extern "C" BOOL WINAPI DllMain( HANDLE hModule, DWORD dwReason, LPVOID lpReserved)
{
	switch (dwReason)
	{
		case DLL_PROCESS_ATTACH:
			{
				g_hDLLModule = (HMODULE)hModule;
			}
			break;

		case DLL_PROCESS_DETACH:
			break;

		default:
			break;
	}
    return TRUE;
}


