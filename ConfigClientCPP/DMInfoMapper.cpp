/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include "meomodel.h"
#include "DMInfoMapper.h"

DataManagerConfig*
EMSDMInfoMapper::Map( const auto_ptr<meoconfig::data_manager>& dmConfig )
{
	DataManagerConfig* pRet = NULL;

	if( dmConfig.get() )
	{
		pRet = new DataManagerConfig();
		if( pRet )
		{
			pRet->SetID( dmConfig.get()->id() );
			pRet->SetCheckPeriod( dmConfig.get()->check_period() );

			pRet->SetDBDrive( dmConfig.get()->db_drive() );
			pRet->SetDBName( dmConfig.get()->db_name() );
			pRet->SetDirPath( dmConfig.get()->directory_path() );
			pRet->SetMinFreeDeskSpace( dmConfig.get()->min_free_disk_space() );

			{
				list<DataSourceConfig> lstDataSrc;
				meoconfig::data_source_config::data_source_sequence dsSeq = dmConfig.get()->data_source_config().data_source(); 
				for( int i = 0; i < dsSeq.size(); i++ )
				{
					DataSourceConfig oDSConfig;
					meoconfig::data_source_config::data_source_type dataSrc = dsSeq.at(i);

					oDSConfig.SetID( dataSrc.id() );
					oDSConfig.SetName( dataSrc.name() );
					oDSConfig.SetType( dataSrc.type() );
					oDSConfig.SetTimeLimit( dataSrc.time_limit() );
					oDSConfig.SetMaxNumOfFiles( dataSrc.max_number_files() );
					oDSConfig.SetMaxFileSize( dataSrc.max_file_size() );

					lstDataSrc.push_back( oDSConfig );
				}

				pRet->SetDataSource( lstDataSrc );
			}
		}
	}

	return pRet;
}
