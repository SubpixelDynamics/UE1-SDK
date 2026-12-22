/*=============================================================================
	UnPathLogicNative.h: Native function lookup table for static libraries.
	Copyright 2022 OldUnreal. All Rights Reserved.

	Revision history:
		* Created by Stijn Volckaert
=============================================================================*/

#ifndef UNPATHLOGICNATIVE_H
#define UNPATHLOGICNATIVE_H

DECLARE_NATIVE_TYPE(PathLogic,UPathLogicManager);

#define AUTO_INITIALIZE_REGISTRANTS_PATHLOGIC	\
	UPathLogicManager::StaticClass();

#endif
