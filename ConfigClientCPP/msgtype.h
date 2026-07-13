/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*
********************************************************************************/

#ifndef __MSG_TYPE_H__
#define __MSG_TYPE_H__

typedef enum tagMsgType
{
	MSG_TYPE_UNKNOWN = 0,
	MSG_TYPE_TEXT = 1,
	MSG_TYPE_BINARY = 2
} MSGTYPE;

#endif