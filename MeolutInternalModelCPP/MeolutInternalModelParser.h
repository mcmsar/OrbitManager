/*******************************************************************************
*	Copyright (c) 2013 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __MEOLUT_INTERNAL_MODEL_PARSER_H__
#define __MEOLUT_INTERNAL_MODEL_PARSER_H__

#include <string>
#include "EphemerisCL.h"
#include "Calib406CL.h"
#include <list>

using namespace std;

class  __declspec(dllexport) MeolutInternalModelParser
{
public:

	MeolutInternalModelParser();
	~MeolutInternalModelParser();
	Ephemeris* parseEphemerisXML( const char* szInput );
	list<Calib406*> parseToaFoaXML( const char* szInput );

private:

};
    
#endif // __MEOLUT_INTERNAL_MODEL_PARSER_H__