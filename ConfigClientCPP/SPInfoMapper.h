/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __SP_INFO_MAPPER_H__
#define __SP_INFO_MAPPER_H__

#include <string>
#include "meosysclient.h"
#include <list>

using namespace std;

class EMSSPInfoMapper
{
public:
 
	static SPConfig*        Map( const auto_ptr<meoconfig::sp> pSPConfig );
	static SPParamsConfig*  Map( const auto_ptr<meoconfig::sp_param> pSPParams );

private:

};
    
#endif