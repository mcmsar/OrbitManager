/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __FP_INFO_MAPPER_H__
#define __FP_INFO_MAPPER_H__

#include <string>
#include "meosysclient.h"
#include <list>

using namespace std;

class EMSFPInfoMapper
{
public:
 
	static FPConfig* Map( const auto_ptr<meoconfig::fp> pFPConfig );

private:

};
    
#endif // __FP_INFO_MAPPER_H__