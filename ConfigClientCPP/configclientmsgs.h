/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*
********************************************************************************/
#ifndef INC_CONFIGCLIENT_MSGS
#define INC_CONFIGCLIENT_MSGS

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
// MessageId: CONFCLI_BASE_CODE
//
// MessageText:
//
// Configuration Client
//
#define CONFCLI_BASE_CODE                ((EMS_RESULT)0x0004F500L)

//
// MessageId: CONFGCLI_HTTPGET_FAIL
//
// MessageText:
//
// Configuration Client exception performing HTTP GET.  HTTP Status code = %1.  HTTP Reason = %2.
//
#define CONFGCLI_HTTPGET_FAIL            ((EMS_RESULT)0x8004F501L)

//
// MessageId: CONFGCLI_HTTPGET_FAIL_NO_RESPONSE
//
// MessageText:
//
// Configuration Client exception performing HTTP GET.  HTTP Server is not responding, URL is http://%1:%2/%3.
//
#define CONFGCLI_HTTPGET_FAIL_NO_RESPONSE ((EMS_RESULT)0x8004F502L)

//
// MessageId: SATCLIENT_PARSE_FAILURE
//
// MessageText:
//
// Configuration Client for Satellite encountered a configuration parsing exception.  Details:  %1.
//
#define SATCLIENT_PARSE_FAILURE          ((EMS_RESULT)0x8004F503L)

//
// MessageId: SATCLIENT_PARSE_SCHEMA_FAILURE
//
// MessageText:
//
// Configuration Client for Satellite encountered a schema exception while parsing configuration.  Details:  %1.
//
#define SATCLIENT_PARSE_SCHEMA_FAILURE   ((EMS_RESULT)0x8004F504L)

//
// MessageId: SATCLIENT_GENERAL_FAILURE
//
// MessageText:
//
// Configuration Client for Satellite encountered an exception while parsing configuration.  Details:  %1.
//
#define SATCLIENT_GENERAL_FAILURE        ((EMS_RESULT)0x8004F505L)

//
// MessageId: PIPEMQCLIENT_PARSE_FAILURE
//
// MessageText:
//
// Configuration Client for Pipe to MQ Bridging encountered a configuration parsing exception.  Details:  %1.
//
#define PIPEMQCLIENT_PARSE_FAILURE       ((EMS_RESULT)0x8004F506L)

//
// MessageId: PIPEMQCLIENT_PARSE_SCHEMA_FAILURE
//
// MessageText:
//
// Configuration Client for Pipe to MQ Bridging encountered a schema exception while parsing configuration.  Details:  %1.
//
#define PIPEMQCLIENT_PARSE_SCHEMA_FAILURE ((EMS_RESULT)0x8004F507L)

//
// MessageId: PIPEMQCLIENT_GENERAL_FAILURE
//
// MessageText:
//
// Configuration Client for Pipe to MQ Bridging encountered an exception while parsing configuration.  Details:  %1.
//
#define PIPEMQCLIENT_GENERAL_FAILURE     ((EMS_RESULT)0x8004F508L)

//
// MessageId: BEACLIENT_PARSE_FAILURE
//
// MessageText:
//
// Configuration Client for Beacon encountered a configuration parsing exception.  Details:  %1.
//
#define BEACLIENT_PARSE_FAILURE          ((EMS_RESULT)0x8004F509L)

//
// MessageId: BEACLIENT_PARSE_SCHEMA_FAILURE
//
// MessageText:
//
// Configuration Client for Beacon encountered a schema exception while parsing configuration.  Details:  %1.
//
#define BEACLIENT_PARSE_SCHEMA_FAILURE   ((EMS_RESULT)0x8004F50AL)

//
// MessageId: BEACLIENT_GENERAL_FAILURE
//
// MessageText:
//
// Configuration Client for Beacon encountered an exception while parsing configuration.  Details:  %1.
//
#define BEACLIENT_GENERAL_FAILURE        ((EMS_RESULT)0x8004F50BL)

//
// MessageId: CCODECLIENT_PARSE_FAILURE
//
// MessageText:
//
// Configuration Client for CountryCode encountered a configuration parsing exception.  Details:  %1.
//
#define CCODECLIENT_PARSE_FAILURE        ((EMS_RESULT)0x8004F50CL)

//
// MessageId: CCODECLIENT_PARSE_SCHEMA_FAILURE
//
// MessageText:
//
// Configuration Client for CountryCode encountered a schema exception while parsing configuration.  Details:  %1.
//
#define CCODECLIENT_PARSE_SCHEMA_FAILURE ((EMS_RESULT)0x8004F50DL)

//
// MessageId: CCODECLIENT_GENERAL_FAILURE
//
// MessageText:
//
// Configuration Client for CountryCode encountered an exception while parsing configuration.  Details:  %1.
//
#define CCODECLIENT_GENERAL_FAILURE      ((EMS_RESULT)0x8004F50EL)

//
// MessageId: MEOSYSTEMCLIENT_LUT_PARSE_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem LUTConfig encountered a configuration parsing exception.  Details:  %1.
//
#define MEOSYSTEMCLIENT_LUT_PARSE_FAILURE ((EMS_RESULT)0x8004F50FL)

//
// MessageId: MEOSYSTEMCLIENT_LUT_PARSE_SCHEMA_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem LUTConfig encountered a schema exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_LUT_PARSE_SCHEMA_FAILURE ((EMS_RESULT)0x8004F510L)

//
// MessageId: MEOSYSTEMCLIENT_LUT_GENERAL_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem LUTConfig encountered an exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_LUT_GENERAL_FAILURE ((EMS_RESULT)0x8004F511L)

//
// MessageId: MEOSYSTEMCLIENT_MEOLUT_PARSE_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem MEOLUTConfig encountered a configuration parsing exception.  Details:  %1.
//
#define MEOSYSTEMCLIENT_MEOLUT_PARSE_FAILURE ((EMS_RESULT)0x8004F512L)

//
// MessageId: MEOSYSTEMCLIENT_MEOLUT_PARSE_SCHEMA_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem MEOLUTConfig encountered a schema exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_MEOLUT_PARSE_SCHEMA_FAILURE ((EMS_RESULT)0x8004F513L)

//
// MessageId: MEOSYSTEMCLIENT_MEOLUT_GENERAL_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem MEOLUTConfig encountered an exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_MEOLUT_GENERAL_FAILURE ((EMS_RESULT)0x8004F514L)

//
// MessageId: MEOSYSTEMCLIENT_CLOCK_PARSE_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem ClockConfig encountered a configuration parsing exception.  Details:  %1.
//
#define MEOSYSTEMCLIENT_CLOCK_PARSE_FAILURE ((EMS_RESULT)0x8004F515L)

//
// MessageId: MEOSYSTEMCLIENT_CLOCK_PARSE_SCHEMA_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem ClockConfig encountered a schema exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_CLOCK_PARSE_SCHEMA_FAILURE ((EMS_RESULT)0x8004F516L)

//
// MessageId: MEOSYSTEMCLIENT_CLOCK_GENERAL_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem ClockConfig encountered an exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_CLOCK_GENERAL_FAILURE ((EMS_RESULT)0x8004F517L)

//
// MessageId: MEOSYSTEMCLIENT_FP_CONFIG_PARSE_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem FPConfig encountered a configuration parsing exception.  Details:  %1.
//
#define MEOSYSTEMCLIENT_FP_CONFIG_PARSE_FAILURE ((EMS_RESULT)0x8004F518L)

//
// MessageId: MEOSYSTEMCLIENT_FP_CONFIG_PARSE_SCHEMA_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem FPConfig encountered a schema exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_FP_CONFIG_PARSE_SCHEMA_FAILURE ((EMS_RESULT)0x8004F519L)

//
// MessageId: MEOSYSTEMCLIENT_FP_CONFIG_GENERAL_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem FPConfig encountered an exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_FP_CONFIG_GENERAL_FAILURE ((EMS_RESULT)0x8004F51AL)

//
// MessageId: MEOSYSTEMCLIENT_SP_CONFIG_PARSE_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem SPConfig encountered a configuration parsing exception.  Details:  %1.
//
#define MEOSYSTEMCLIENT_SP_CONFIG_PARSE_FAILURE ((EMS_RESULT)0x8004F51BL)

//
// MessageId: MEOSYSTEMCLIENT_SP_CONFIG_PARSE_SCHEMA_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem SPConfig encountered a schema exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_SP_CONFIG_PARSE_SCHEMA_FAILURE ((EMS_RESULT)0x8004F51CL)

//
// MessageId: MEOSYSTEMCLIENT_SP_CONFIG_GENERAL_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem SPConfig encountered an exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_SP_CONFIG_GENERAL_FAILURE ((EMS_RESULT)0x8004F51DL)

//
// MessageId: MEOSYSTEMCLIENT_SP_PARAMS_CONFIG_PARSE_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem SP Params Config encountered a configuration parsing exception.  Details:  %1.
//
#define MEOSYSTEMCLIENT_SP_PARAMS_CONFIG_PARSE_FAILURE ((EMS_RESULT)0x8004F51EL)

//
// MessageId: MEOSYSTEMCLIENT_SP_PARAMS_CONFIG_PARSE_SCHEMA_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem SP Params Config encountered a schema exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_SP_PARAMS_CONFIG_PARSE_SCHEMA_FAILURE ((EMS_RESULT)0x8004F51FL)

//
// MessageId: MEOSYSTEMCLIENT_SP_PARAMS_CONFIG_GENERAL_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem SP Params Config encountered an exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_SP_PARAMS_CONFIG_GENERAL_FAILURE ((EMS_RESULT)0x8004F520L)

//
// MessageId: MEOSYSTEMCLIENT_DM_PARSE_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem DataManager Config encountered a configuration parsing exception.  Details:  %1.
//
#define MEOSYSTEMCLIENT_DM_PARSE_FAILURE ((EMS_RESULT)0x8004F521L)

//
// MessageId: MEOSYSTEMCLIENT_DM_PARSE_SCHEMA_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem DataManager Config encountered a schema exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_DM_PARSE_SCHEMA_FAILURE ((EMS_RESULT)0x8004F522L)

//
// MessageId: MEOSYSTEMCLIENT_DM_GENERAL_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem DataManager Config encountered an exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_DM_GENERAL_FAILURE ((EMS_RESULT)0x8004F523L)

//
// MessageId: MEOSYSTEMCLIENT_SERVICES_PARSE_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem WinServices Config encountered a configuration parsing exception.  Details:  %1.
//
#define MEOSYSTEMCLIENT_SERVICES_PARSE_FAILURE ((EMS_RESULT)0x8004F524L)

//
// MessageId: MEOSYSTEMCLIENT_SERVICES_PARSE_SCHEMA_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem WinServices Config encountered a schema exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_SERVICES_PARSE_SCHEMA_FAILURE ((EMS_RESULT)0x8004F525L)

//
// MessageId: MEOSYSTEMCLIENT_SERVICES_GENERAL_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem WinServices Config encountered an exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_SERVICES_GENERAL_FAILURE ((EMS_RESULT)0x8004F526L)

//
// MessageId: MEOSYSTEMCLIENT_LP_CONFIG_PARSE_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem LPConfig Config encountered a configuration parsing exception.  Details:  %1.
//
#define MEOSYSTEMCLIENT_LP_CONFIG_PARSE_FAILURE ((EMS_RESULT)0x8004F527L)

//
// MessageId: MEOSYSTEMCLIENT_LP_CONFIG_PARSE_SCHEMA_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem LPConfig Config encountered a schema exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_LP_CONFIG_PARSE_SCHEMA_FAILURE ((EMS_RESULT)0x8004F528L)

//
// MessageId: MEOSYSTEMCLIENT_LP_CONFIG_GENERAL_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem LPConfig Config encountered an exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_LP_CONFIG_GENERAL_FAILURE ((EMS_RESULT)0x8004F529L)

//
// MessageId: MEOSYSTEMCLIENT_LP_PARAMS_CONFIG_PARSE_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem LP Params Config encountered a configuration parsing exception.  Details:  %1.
//
#define MEOSYSTEMCLIENT_LP_PARAMS_CONFIG_PARSE_FAILURE ((EMS_RESULT)0x8004F52AL)

//
// MessageId: MEOSYSTEMCLIENT_LP_PARAMS_CONFIG_PARSE_SCHEMA_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem LP Params Config encountered a schema exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_LP_PARAMS_CONFIG_PARSE_SCHEMA_FAILURE ((EMS_RESULT)0x8004F52BL)

//
// MessageId: MEOSYSTEMCLIENT_LP_PARAMS_CONFIG_GENERAL_FAILURE
//
// MessageText:
//
// Configuration Client for MeoSystem LP Params Config encountered an exception while parsing configuration.  Details:  %1.
//
#define MEOSYSTEMCLIENT_LP_PARAMS_CONFIG_GENERAL_FAILURE ((EMS_RESULT)0x8004F52CL)


#endif // INC_CONFIGCLIENT_MSGS
