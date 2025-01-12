// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "D_M_J/D_M_JGameMode.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeD_M_JGameMode() {}

// Begin Cross Module References
D_M_J_API UClass* Z_Construct_UClass_AD_M_JGameMode();
D_M_J_API UClass* Z_Construct_UClass_AD_M_JGameMode_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_AGameModeBase();
UPackage* Z_Construct_UPackage__Script_D_M_J();
// End Cross Module References

// Begin Class AD_M_JGameMode
void AD_M_JGameMode::StaticRegisterNativesAD_M_JGameMode()
{
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(AD_M_JGameMode);
UClass* Z_Construct_UClass_AD_M_JGameMode_NoRegister()
{
	return AD_M_JGameMode::StaticClass();
}
struct Z_Construct_UClass_AD_M_JGameMode_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "HideCategories", "Info Rendering MovementReplication Replication Actor Input Movement Collision Rendering HLOD WorldPartition DataLayers Transformation" },
		{ "IncludePath", "D_M_JGameMode.h" },
		{ "ModuleRelativePath", "D_M_JGameMode.h" },
		{ "ShowCategories", "Input|MouseInput Input|TouchInput" },
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<AD_M_JGameMode>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_AD_M_JGameMode_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_AGameModeBase,
	(UObject* (*)())Z_Construct_UPackage__Script_D_M_J,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_AD_M_JGameMode_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_AD_M_JGameMode_Statics::ClassParams = {
	&AD_M_JGameMode::StaticClass,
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
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_AD_M_JGameMode_Statics::Class_MetaDataParams), Z_Construct_UClass_AD_M_JGameMode_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_AD_M_JGameMode()
{
	if (!Z_Registration_Info_UClass_AD_M_JGameMode.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_AD_M_JGameMode.OuterSingleton, Z_Construct_UClass_AD_M_JGameMode_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_AD_M_JGameMode.OuterSingleton;
}
template<> D_M_J_API UClass* StaticClass<AD_M_JGameMode>()
{
	return AD_M_JGameMode::StaticClass();
}
DEFINE_VTABLE_PTR_HELPER_CTOR(AD_M_JGameMode);
AD_M_JGameMode::~AD_M_JGameMode() {}
// End Class AD_M_JGameMode

// Begin Registration
struct Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JGameMode_h_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_AD_M_JGameMode, AD_M_JGameMode::StaticClass, TEXT("AD_M_JGameMode"), &Z_Registration_Info_UClass_AD_M_JGameMode, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(AD_M_JGameMode), 2938723152U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JGameMode_h_2626434038(TEXT("/Script/D_M_J"),
	Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JGameMode_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JGameMode_h_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
