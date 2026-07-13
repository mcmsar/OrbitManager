/*******************************************************************************
*	Copyright (c) 2013 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __CALIB406_MAPPER_H__
#define __CALIB406_MAPPER_H__

#include <string>
#include "Calib406CL.h"
#include <list>

using namespace std;

class HGTCalib406Mapper
{
public:
 
	static list<Calib406*> Map( const auto_ptr<packet_schema::TOA_FOA_LIST> pToaFoaList );
	static Calib406* Map( const auto_ptr<packet_schema::TOA_FOA_DATA> pToaFoaData );

private:
	static DWORD _MEOFlagsToDataFlags( WORD wMEOFlags );

};
    
#endif // __CALIB406_MAPPER_H__