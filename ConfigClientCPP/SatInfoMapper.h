/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __SAT_INFO_MAPPER_H__
#define __SAT_INFO_MAPPER_H__

#include <string>
#include "satclient.h"
#include <list>

using namespace std;

class EMSSatInfoMapper
{
public:
 
	static list<SatConfig*> Map( const auto_ptr<meoconfig::sats> pSatsConfig );
	static SatConfig* Map( const auto_ptr<meoconfig::sat> pSatConfig );

private:

};
    
#endif // __SAT_INFO_MAPPER_H__