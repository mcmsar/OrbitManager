/****************************************************************************
*	Copyright (c) 2013 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*
*****************************************************************************/

#ifndef __MCC_TLE_CONSUMER_H__
#define __MCC_TLE_CONSUMER_H__

#include "mqconsumer.h"

#include "satclient.h"
#include <string>

class MCCTLEConsumer : public MQConsumer
{
	public:
		MCCTLEConsumer( const std::string& brokerURI,
					 const std::string& destinationName, 
					 int numMessages,
					 bool useTopic = false,
					 bool sessionTransacted = false,
					 int waitMillis = 10000 );

		virtual ~MCCTLEConsumer();

		virtual void onMessage( const Message* message ) throw();

		HANDLE getMessageEventHandle() const { return m_hMessageEvent; }

		void SetLutID( ULONG ulLutID ) { m_ulLutID = ulLutID;}


	private:
		MCCTLEConsumer( const MCCTLEConsumer& );
		MCCTLEConsumer& operator= ( const MCCTLEConsumer& );
		void _Initialize();
		void _SetOrbits();

		std::string _ConvertToDateTimeStringWithNS( INT64 nanoSecs );
		double _GetPriorityDelayValueFromSatID ( SatConfig* satConfig, double val);

	private:
		apr_thread_mutex_t* mutexCommands;
		HANDLE				m_hMessageEvent;

		ULONG						m_ulLutID;

		// private constants
		static const wchar_t* ms_cwszLastRcvdFileName;
};

#endif	// __MCC_TLE_CONSUMER_H__