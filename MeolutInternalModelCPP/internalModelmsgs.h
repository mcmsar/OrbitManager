/*******************************************************************************
*	Copyright (c) 2013 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*
********************************************************************************/
#ifndef INC_INTERNAL_MODEL_MSGS
#define INC_INTERNAL_MODEL_MSGS

#ifndef INC_EMSERROR
#include "emserror.h"
#endif

//
//  Values are 32 bit values laid out as follows:
//
//   3 3 2 2 2 2 2 2 2 2 2 2 1 1 1 1 1 1 1 1 1 1
//   1 0 9 8 7 6 5 4 3 2 1 0 9 8 7 6 5 4 3 2 1 0 9 8 7 6 5 4 3 2 1 0
//  +---+-+-+-----------------------+-------------------------------+
//  |Sev|C|R|     Facility          |               Code            |
//  +---+-+-+-----------------------+-------------------------------+
//
//  where
//
//      Sev - is the severity code
//
//          00 - Success
//          01 - Informational
//          10 - Warning
//          11 - Error
//
//      C - is the Customer code flag
//
//      R - is a reserved bit
//
//      Facility - is the facility code
//
//      Code - is the facility's status code
//
//
// Define the facility codes
//


//
// Define the severity codes
//


//
// MessageId: INTMODEL_BASE_CODE
//
// MessageText:
//
// Internal Model
//
#define INTMODEL_BASE_CODE               ((EMS_RESULT)0x0004F550L)

//
// MessageId: MEOINTERNALMODEL_PARSING_FAILURE
//
// MessageText:
//
// MeoLut Internal Model encountered %1 exception.  Details:  %2.
//
#define MEOINTERNALMODEL_PARSING_FAILURE ((EMS_RESULT)0x8004F551L)

//
// MessageId: MEOINTERNALMODEL_PARSE_SCHEMA_FAILURE
//
// MessageText:
//
// MeoLut Internal Model encountered a schema exception while parsing %1.  Details:  %2.
//
#define MEOINTERNALMODEL_PARSE_SCHEMA_FAILURE ((EMS_RESULT)0x8004F552L)

//
// MessageId: MEOINTERNALMODEL_GENERAL_FAILURE
//
// MessageText:
//
// MeoLut Internal Model encountered a general exception while parsing %1.  Details:  %2.
//
#define MEOINTERNALMODEL_GENERAL_FAILURE ((EMS_RESULT)0x8004F553L)


#endif // INC_INTERNAL_MODEL_MSGS
