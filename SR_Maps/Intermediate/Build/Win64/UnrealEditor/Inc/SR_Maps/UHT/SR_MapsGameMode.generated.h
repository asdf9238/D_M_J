// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "SR_MapsGameMode.h"
#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
#ifdef SR_MAPS_SR_MapsGameMode_generated_h
#error "SR_MapsGameMode.generated.h already included, missing '#pragma once' in SR_MapsGameMode.h"
#endif
#define SR_MAPS_SR_MapsGameMode_generated_h

#define FID_SR_Maps_Source_SR_Maps_SR_MapsGameMode_h_12_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesASR_MapsGameMode(); \
	friend struct Z_Construct_UClass_ASR_MapsGameMode_Statics; \
public: \
	DECLARE_CLASS(ASR_MapsGameMode, AGameModeBase, COMPILED_IN_FLAGS(0 | CLASS_Transient | CLASS_Config), CASTCLASS_None, TEXT("/Script/SR_Maps"), SR_MAPS_API) \
	DECLARE_SERIALIZER(ASR_MapsGameMode)


#define FID_SR_Maps_Source_SR_Maps_SR_MapsGameMode_h_12_ENHANCED_CONSTRUCTORS \
private: \
	/** Private move- and copy-constructors, should never be used */ \
	ASR_MapsGameMode(ASR_MapsGameMode&&); \
	ASR_MapsGameMode(const ASR_MapsGameMode&); \
public: \
	DECLARE_VTABLE_PTR_HELPER_CTOR(SR_MAPS_API, ASR_MapsGameMode); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ASR_MapsGameMode); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(ASR_MapsGameMode) \
	SR_MAPS_API virtual ~ASR_MapsGameMode();


#define FID_SR_Maps_Source_SR_Maps_SR_MapsGameMode_h_9_PROLOG
#define FID_SR_Maps_Source_SR_Maps_SR_MapsGameMode_h_12_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_SR_Maps_Source_SR_Maps_SR_MapsGameMode_h_12_INCLASS_NO_PURE_DECLS \
	FID_SR_Maps_Source_SR_Maps_SR_MapsGameMode_h_12_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


template<> SR_MAPS_API UClass* StaticClass<class ASR_MapsGameMode>();

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_SR_Maps_Source_SR_Maps_SR_MapsGameMode_h


PRAGMA_ENABLE_DEPRECATION_WARNINGS
