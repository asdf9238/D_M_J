// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "SR_Maps/SR_MapsGameMode.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeSR_MapsGameMode() {}

// Begin Cross Module References
ENGINE_API UClass* Z_Construct_UClass_AGameModeBase();
SR_MAPS_API UClass* Z_Construct_UClass_ASR_MapsGameMode();
SR_MAPS_API UClass* Z_Construct_UClass_ASR_MapsGameMode_NoRegister();
UPackage* Z_Construct_UPackage__Script_SR_Maps();
// End Cross Module References

// Begin Class ASR_MapsGameMode
void ASR_MapsGameMode::StaticRegisterNativesASR_MapsGameMode()
{
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(ASR_MapsGameMode);
UClass* Z_Construct_UClass_ASR_MapsGameMode_NoRegister()
{
	return ASR_MapsGameMode::StaticClass();
}
struct Z_Construct_UClass_ASR_MapsGameMode_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "HideCategories", "Info Rendering MovementReplication Replication Actor Input Movement Collision Rendering HLOD WorldPartition DataLayers Transformation" },
		{ "IncludePath", "SR_MapsGameMode.h" },
		{ "ModuleRelativePath", "SR_MapsGameMode.h" },
		{ "ShowCategories", "Input|MouseInput Input|TouchInput" },
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ASR_MapsGameMode>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_ASR_MapsGameMode_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_AGameModeBase,
	(UObject* (*)())Z_Construct_UPackage__Script_SR_Maps,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_ASR_MapsGameMode_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_ASR_MapsGameMode_Statics::ClassParams = {
	&ASR_MapsGameMode::StaticClass,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	0,
	0,
	0x008802ACu,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_ASR_MapsGameMode_Statics::Class_MetaDataParams), Z_Construct_UClass_ASR_MapsGameMode_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_ASR_MapsGameMode()
{
	if (!Z_Registration_Info_UClass_ASR_MapsGameMode.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ASR_MapsGameMode.OuterSingleton, Z_Construct_UClass_ASR_MapsGameMode_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_ASR_MapsGameMode.OuterSingleton;
}
template<> SR_MAPS_API UClass* StaticClass<ASR_MapsGameMode>()
{
	return ASR_MapsGameMode::StaticClass();
}
DEFINE_VTABLE_PTR_HELPER_CTOR(ASR_MapsGameMode);
ASR_MapsGameMode::~ASR_MapsGameMode() {}
// End Class ASR_MapsGameMode

// Begin Registration
struct Z_CompiledInDeferFile_FID_SR_Maps_Source_SR_Maps_SR_MapsGameMode_h_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_ASR_MapsGameMode, ASR_MapsGameMode::StaticClass, TEXT("ASR_MapsGameMode"), &Z_Registration_Info_UClass_ASR_MapsGameMode, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ASR_MapsGameMode), 3489039777U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_SR_Maps_Source_SR_Maps_SR_MapsGameMode_h_400985161(TEXT("/Script/SR_Maps"),
	Z_CompiledInDeferFile_FID_SR_Maps_Source_SR_Maps_SR_MapsGameMode_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_SR_Maps_Source_SR_Maps_SR_MapsGameMode_h_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
