// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "D_M_J/D_M_JSportsCar.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeD_M_JSportsCar() {}

// Begin Cross Module References
D_M_J_API UClass* Z_Construct_UClass_AD_M_JPawn();
D_M_J_API UClass* Z_Construct_UClass_AD_M_JSportsCar();
D_M_J_API UClass* Z_Construct_UClass_AD_M_JSportsCar_NoRegister();
UPackage* Z_Construct_UPackage__Script_D_M_J();
// End Cross Module References

// Begin Class AD_M_JSportsCar
void AD_M_JSportsCar::StaticRegisterNativesAD_M_JSportsCar()
{
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(AD_M_JSportsCar);
UClass* Z_Construct_UClass_AD_M_JSportsCar_NoRegister()
{
	return AD_M_JSportsCar::StaticClass();
}
struct Z_Construct_UClass_AD_M_JSportsCar_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n *  Sports car wheeled vehicle implementation\n */" },
#endif
		{ "HideCategories", "Navigation" },
		{ "IncludePath", "D_M_JSportsCar.h" },
		{ "ModuleRelativePath", "D_M_JSportsCar.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Sports car wheeled vehicle implementation" },
#endif
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<AD_M_JSportsCar>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_AD_M_JSportsCar_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_AD_M_JPawn,
	(UObject* (*)())Z_Construct_UPackage__Script_D_M_J,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_AD_M_JSportsCar_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_AD_M_JSportsCar_Statics::ClassParams = {
	&AD_M_JSportsCar::StaticClass,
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
	0x009000A5u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_AD_M_JSportsCar_Statics::Class_MetaDataParams), Z_Construct_UClass_AD_M_JSportsCar_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_AD_M_JSportsCar()
{
	if (!Z_Registration_Info_UClass_AD_M_JSportsCar.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_AD_M_JSportsCar.OuterSingleton, Z_Construct_UClass_AD_M_JSportsCar_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_AD_M_JSportsCar.OuterSingleton;
}
template<> D_M_J_API UClass* StaticClass<AD_M_JSportsCar>()
{
	return AD_M_JSportsCar::StaticClass();
}
DEFINE_VTABLE_PTR_HELPER_CTOR(AD_M_JSportsCar);
AD_M_JSportsCar::~AD_M_JSportsCar() {}
// End Class AD_M_JSportsCar

// Begin Registration
struct Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JSportsCar_h_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_AD_M_JSportsCar, AD_M_JSportsCar::StaticClass, TEXT("AD_M_JSportsCar"), &Z_Registration_Info_UClass_AD_M_JSportsCar, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(AD_M_JSportsCar), 2730090599U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JSportsCar_h_711480657(TEXT("/Script/D_M_J"),
	Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JSportsCar_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JSportsCar_h_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
