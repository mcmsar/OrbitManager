/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*
********************************************************************************/

#ifndef __DIRECTION_H__
#define __DIRECTION_H__

typedef enum tagDirectionType
{
	MSG_DIRECTION_UNKNOWN = 0,
	MSG_DIRECTION_PIPETOMQ = 1,
	MSG_DIRECTION_MQTOPIPE = 2
} DIRECTION_TYPE;

#endif