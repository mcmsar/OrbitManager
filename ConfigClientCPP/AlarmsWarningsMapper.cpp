/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/
#include "meomodel.h"
#include "AlarmsWarningsMapper.h"

map<string,KeyValueItem> 
EMSAlarmsWarningsMapper::Map( const auto_ptr<meoconfig::alarms> pAlarmsConfig )
{
	map<string,KeyValueItem> mapAlarms;

	meoconfig::alarms* alarms = pAlarmsConfig.get();

	if( alarms )
	{
		try
		{
			meoconfig::alarms::alarm_sequence seqMap = alarms->alarm();
			seqMap.begin();

			int iMapSize = seqMap.size();

			for( int i = 0; i < iMapSize; i++ )
			{
				auto_ptr<meoconfig::alarm> alarmConfig( new meoconfig::alarm(seqMap.at(i)) );

				if( alarmConfig.get() )
				{
					KeyValueItem oAlarm;
					oAlarm.SetID( alarmConfig.get()->id() );
					oAlarm.SetDescription( alarmConfig.get()->description() );
					oAlarm.SetValue( alarmConfig.get()->value() );
					mapAlarms.insert( pair<string,KeyValueItem>( oAlarm.GetID(), oAlarm ) );
				}
			}
		}
		catch( ... )
		{
			// log it.
			throw;
		}
	}

	return mapAlarms;
}

map<string,KeyValueItem> 
EMSAlarmsWarningsMapper::Map( const auto_ptr<meoconfig::warnings> pWarningsConfig )
{
	map<string,KeyValueItem> mapWarnings;

	meoconfig::warnings* warnings = pWarningsConfig.get();

	if( warnings )
	{
		try
		{
			meoconfig::warnings::warning_sequence seqMap = warnings->warning();
			seqMap.begin();

			int iMapSize = seqMap.size();

			for( int i = 0; i < iMapSize; i++ )
			{
				auto_ptr<meoconfig::warning> warningConfig( new meoconfig::warning(seqMap.at(i)) );

				if( warningConfig.get() )
				{
					KeyValueItem oWarning;
					oWarning.SetID( warningConfig.get()->id() );
					oWarning.SetDescription( warningConfig.get()->description() );
					oWarning.SetValue( warningConfig.get()->value() );
					mapWarnings.insert( pair<string,KeyValueItem>( oWarning.GetID(), oWarning ) );
				}
			}
		}
		catch( ... )
		{
			// log it.
			throw;
		}
	}

	return mapWarnings;
}
