/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __LUT_INFO_MAPPER_H__
#define __LUT_INFO_MAPPER_H__

#include <string>
#include "meosysclient.h"
#include <list>

using namespace std;

class EMSLutInfoMapper
{
public:
 
	static LUTConfig*       Map( const auto_ptr<meoconfig::lut> LutConfig );
	static list<LUTConfig*> Map( const auto_ptr<meoconfig::luts> pLUTsConfig );
	static MEOLUTConfig*    Map( const meoconfig::meo_system::meolut_type& LutConfig );
	static EMSClocksConfig* Map( const auto_ptr<meoconfig::clock> pClockConfig );

private:

};
    
#endif // __LUT_INFO_MAPPER_H__