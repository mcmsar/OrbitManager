/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __AW_MAPPER_H__
#define __AW_MAPPER_H__

#include <string>
#include "alarmswarningsclient.h"
#include <list>

using namespace std;

class EMSAlarmsWarningsMapper
{
public:
 
	static map<string,KeyValueItem> Map( const auto_ptr<meoconfig::alarms> pAlarmsConfig );
	static map<string,KeyValueItem> Map( const auto_ptr<meoconfig::warnings> pWarningsConfig );

private:

};
    
#endif