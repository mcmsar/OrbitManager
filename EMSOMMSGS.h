#ifndef INC_OMMSGS
#define INC_OMMSGS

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
// MessageId: EMS_OM_BASE_CODE
//
// MessageText:
//
// EMS Orbit Manager Error
//
#define EMS_OM_BASE_CODE                 ((EMS_RESULT)0x0004F200L)

//
// MessageId: EMS_OM_SERVICE_START
//
// MessageText:
//
// EMS Orbit Manager Service Started
//
#define EMS_OM_SERVICE_START             ((EMS_RESULT)0x0004F201L)

//
// MessageId: EMS_OM_SERVICE_STOP
//
// MessageText:
//
// EMS Orbit Manager Service Stopped
//
#define EMS_OM_SERVICE_STOP              ((EMS_RESULT)0x0004F202L)

//
// MessageId: EMS_OM_EXCEPTION
//
// MessageText:
//
// EMS Orbit Manager Exception thrown: %1
//
#define EMS_OM_EXCEPTION                 ((EMS_RESULT)0x8004F203L)

//
// MessageId: EMS_OM_TRACER
//
// MessageText:
//
// EMS Orbit Manager - Trace %1.
//
#define EMS_OM_TRACER                    ((EMS_RESULT)0x0004F204L)

//
// MessageId: EMS_OM_EXCEPTION_TRACE
//
// MessageText:
//
// EMS Orbit Manager - Exception thrown: File: %1 Line: %2 hr = %3
//
#define EMS_OM_EXCEPTION_TRACE           ((EMS_RESULT)0x8004F205L)

//
// MessageId: EMS_OM_CONFIGITEM_NOTFOUND
//
// MessageText:
//
// EMS Orbit Manager - Unable to find config item Group: %1 GroupID: %2 Key: %3.
//
#define EMS_OM_CONFIGITEM_NOTFOUND       ((EMS_RESULT)0x8004F206L)

//
// MessageId: EMS_OM_GETTING_GLO_EPHEM
//
// MessageText:
//
// EMS Orbit Manager is retrieving ephemeris for Glonass satellites.
//
#define EMS_OM_GETTING_GLO_EPHEM         ((EMS_RESULT)0x0004F207L)

//
// MessageId: EMS_OM_GOT_GLO_EPHEM
//
// MessageText:
//
// EMS Orbit Manager retrieved ephemeris for (%1) Glonass satellites.
//
#define EMS_OM_GOT_GLO_EPHEM             ((EMS_RESULT)0x0004F208L)

//
// MessageId: EMS_OM_GETTING_GAL_EPHEM
//
// MessageText:
//
// EMS Orbit Manager is retrieving ephemeris for Galileo satellites.
//
#define EMS_OM_GETTING_GAL_EPHEM         ((EMS_RESULT)0x0004F209L)

//
// MessageId: EMS_OM_GETTING_BDS_EPHEM
//
// MessageText:
//
// EMS Orbit Manager is retrieving ephemeris for Beidou satellites.
//
#define EMS_OM_GETTING_BDS_EPHEM         ((EMS_RESULT)0x0004F20AL)

//
// MessageId: EMS_OM_GOT_GAL_EPHEM
//
// MessageText:
//
// EMS Orbit Manager retrieved ephemeris for (%1) Galileo satellites.
//
#define EMS_OM_GOT_GAL_EPHEM             ((EMS_RESULT)0x0004F20BL)

//
// MessageId: EMS_OM_GOT_BDS_EPHEM
//
// MessageText:
//
// EMS Orbit Manager retrieved ephemeris for (%1) Beidou satellites.
//
#define EMS_OM_GOT_BDS_EPHEM             ((EMS_RESULT)0x0004F20CL)

//
// MessageId: EMS_OM_GETTING_GPS_EPHEM
//
// MessageText:
//
// EMS Orbit Manager is retrieving ephemeris for GPS satellites.
//
#define EMS_OM_GETTING_GPS_EPHEM         ((EMS_RESULT)0x0004F20DL)

//
// MessageId: EMS_OM_GOT_GPS_EPHEM
//
// MessageText:
//
// EMS Orbit Manager retrieved ephemeris for (%1) GPS satellites.
//
#define EMS_OM_GOT_GPS_EPHEM             ((EMS_RESULT)0x0004F20EL)

//
// MessageId: EMS_OM_ORBIT_NOT_CURRENT
//
// MessageText:
//
// EMS Orbit Manager - Orbit vector for satellite %1 is older than 2 days.
//
#define EMS_OM_ORBIT_NOT_CURRENT         ((EMS_RESULT)0x8004F20FL)

//
// MessageId: EMS_OM_ORBIT_NOT_AVAILABLE
//
// MessageText:
//
// EMS Orbit Manager - Orbit vector for sat %1 (Norad %2) is not available.
//
#define EMS_OM_ORBIT_NOT_AVAILABLE       ((EMS_RESULT)0x8004F210L)

//
// MessageId: EMS_OM_ORBIT_NOT_UPDATED
//
// MessageText:
//
// EMS Orbit Manager - Orbit vector for sat %1 (Norad %2) could not be updated.
//
#define EMS_OM_ORBIT_NOT_UPDATED         ((EMS_RESULT)0x8004F211L)

//
// MessageId: EMS_OM_ORBIT_LOADED
//
// MessageText:
//
// EMS Orbit Manager - Orbit vector for sat %1 (Norad %2) has been loaded by the system, Epoch time = %3.
//
#define EMS_OM_ORBIT_LOADED              ((EMS_RESULT)0x0004F212L)

//
// MessageId: EMS_OM_JAVAD_CONNECT_FAILED
//
// MessageText:
//
// EMS Orbit Manager - Connection to Javad GNSS failed.
//
#define EMS_OM_JAVAD_CONNECT_FAILED      ((EMS_RESULT)0xC004F213L)

//
// MessageId: EMS_OM_GNSS_INITIALIZATION_FAILED
//
// MessageText:
//
// EMS Orbit Manager - Initialization of the GNSS failed.
//
#define EMS_OM_GNSS_INITIALIZATION_FAILED ((EMS_RESULT)0xC004F214L)

//
// MessageId: EMS_OM_ORBIT_NOT_LOADED
//
// MessageText:
//
// EMS Orbit Manager - Orbit vector for sat %1 (Norad %2) was not loaded by the system.
//
#define EMS_OM_ORBIT_NOT_LOADED          ((EMS_RESULT)0x8004F215L)

//
// MessageId: EMS_OM_INIT_JAVAD_EPHEM
//
// MessageText:
//
// EMS Orbit Manager is sending a request to Javad GNSS to output all ephemeris.
//
#define EMS_OM_INIT_JAVAD_EPHEM          ((EMS_RESULT)0x0004F216L)

//
// MessageId: EMS_OM_DUPL_ORBIT_VECTOR_POSVELERR
//
// MessageText:
//
// Duplicate orbit vector received[satID=%1, source=%2, dTimeDiff=%3, b%4Hours=%5, bValid=%6, dPosErr=%7:dVelErr=%8, bPosVelBelowThresholds=%9, bInstallNewTLE=%10] 
//
#define EMS_OM_DUPL_ORBIT_VECTOR_POSVELERR ((EMS_RESULT)0x0004F217L)

//
// MessageId: EMS_OM_EPHEMERIS_SERIALIZATION_FAILURE
//
// MessageText:
//
// EMS Orbit Manager was unable to serialize the ephemeris. Error:  %1.
//
#define EMS_OM_EPHEMERIS_SERIALIZATION_FAILURE ((EMS_RESULT)0x8004F218L)

//
// MessageId: EMS_OM_ORBITEXT_SERIALIZATION_FAILURE
//
// MessageText:
//
// EMS Orbit Manager was unable to serialize the orbit text. Error:  %1.
//
#define EMS_OM_ORBITEXT_SERIALIZATION_FAILURE ((EMS_RESULT)0x8004F219L)

//
// MessageId: EMS_OM_NEW_EPHEMERIS_UPDATE
//
// MessageText:
//
// EMS Orbit Manager received new ephemeris data.
//
#define EMS_OM_NEW_EPHEMERIS_UPDATE      ((EMS_RESULT)0x0004F21AL)

//
// MessageId: EMS_OM_NEW_TLE_UPDATE
//
// MessageText:
//
// EMS Orbit Manager received new TLE data.
//
#define EMS_OM_NEW_TLE_UPDATE            ((EMS_RESULT)0x0004F21BL)

//
// MessageId: EMS_OM_EPHEMERIS_UPDATE_FAILURE
//
// MessageText:
//
// EMS Orbit Manager failed to process the received ephemeris data. Error:  %1.
//
#define EMS_OM_EPHEMERIS_UPDATE_FAILURE  ((EMS_RESULT)0x8004F21CL)

//
// MessageId: EMS_OM_TLE_UPDATE_FAILURE
//
// MessageText:
//
// EMS Orbit Manager failed to process the received TLE data. Error:  %1.
//
#define EMS_OM_TLE_UPDATE_FAILURE        ((EMS_RESULT)0x8004F21DL)

//
// MessageId: EMS_OM_ERR_ORBIT_SOURCE_PRIORITY_SATISFY
//
// MessageText:
//
// EMS Orbit Manager reports orbit priority value does satisfy %11 [satID=%1, source=%2] 
//
#define EMS_OM_ERR_ORBIT_SOURCE_PRIORITY_SATISFY ((EMS_RESULT)0x8004F21EL)

//
// MessageId: EMS_OM_ERR_ORBIT_SOURCE_PRIORITY_NOT_SATISFY
//
// MessageText:
//
// EMS Orbit Manager reports orbit priority value does not satisfy %11 [satID=%1, source=%2] 
//
#define EMS_OM_ERR_ORBIT_SOURCE_PRIORITY_NOT_SATISFY ((EMS_RESULT)0x8004F21FL)

//
// MessageId: EMS_OM_ORBIT_VECTOR_REJECTED
//
// MessageText:
//
// EMS Orbit Manager rejected orbit vector[satID=%1, source=%2, dTimeDiff=%3, b%4Hours=%5, bValid=%6, dPosErr=%7:dVelErr=%8, bPosVelBelowThresholds=%9, bInstallNewTLE=%10] 
//
#define EMS_OM_ORBIT_VECTOR_REJECTED     ((EMS_RESULT)0x0004F220L)

//
// MessageId: EMS_OM_CANT_FIND_SATELLITE
//
// MessageText:
//
// EMS Orbit Manager - Can't find satellite in config[satID=%1] 
//
#define EMS_OM_CANT_FIND_SATELLITE       ((EMS_RESULT)0x8004F221L)

//
// MessageId: EMS_OM_TOO_MANY_SATELLITES
//
// MessageText:
//
// EMS Orbit Manager - Max number of satellites exceeded(%1).
//
#define EMS_OM_TOO_MANY_SATELLITES       ((EMS_RESULT)0x8004F222L)

//
// MessageId: EMS_OM_NEW_MCC_TLE_UPDATE
//
// MessageText:
//
// EMS Orbit Manager received new MCC TLE data.
//
#define EMS_OM_NEW_MCC_TLE_UPDATE        ((EMS_RESULT)0x0004F223L)

//
// MessageId: EMS_OM_MCC_TLE_UPDATE_FAILURE
//
// MessageText:
//
// EMS Orbit Manager failed to process the received MCC TLE data. Error:  %1.
//
#define EMS_OM_MCC_TLE_UPDATE_FAILURE    ((EMS_RESULT)0x8004F224L)


#endif // INC_OMMSGS
