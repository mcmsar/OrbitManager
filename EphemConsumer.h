/****************************************************************************
*	Copyright (c) 2013 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*
*****************************************************************************/

#ifndef __EPHEM_CONSUMER_H__
#define __EPHEM_CONSUMER_H__

#include "mqconsumer.h"

class EphemConsumer : public MQConsumer
{
	public:
		EphemConsumer( const std::string& brokerURI,
					   const std::string& destinationName, 
					   int numMessages,
					   bool useTopic = false,
					   bool sessionTransacted = false,
					   int waitMillis = 10000 );

		virtual ~EphemConsumer();

		virtual void onMessage( const Message* message ) throw();

		HANDLE getMessageEventHandle() const { return m_hMessageEvent; }

		void SetTLEProcessor( CEMSProcessTLEMEO* pProcessor ) { m_pGpsProcessTLE = pProcessor;}

		void TestEphem();

	private:
		EphemConsumer( const EphemConsumer& );
		EphemConsumer& operator= ( const EphemConsumer& );
		void _Initialize();

		void _updateEphem( string& xmlEphem );

		EMS_RESULT ValidateGALephemerisPacket(LPEMSEPHEMERISDATA lpEphemData, UINT satID, std::wstring source );

		EMS_RESULT LogValidateError ( UINT satID,  std::wstring source, std::string errorMsg);

	private:
		apr_thread_mutex_t* mutexCommands;
		HANDLE				m_hMessageEvent;

		CEMSProcessTLEMEO*				m_pGpsProcessTLE;

		// private constants
		static const wchar_t* ms_cwszLastRcvdFileName;
};

#endif	// __EPHEM_CONSUMER_H__