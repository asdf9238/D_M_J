// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "D_M_J/D_M_JWheelRear.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeD_M_JWheelRear() {}

// Begin Cross Module References
CHAOSVEHICLES_API UClass* Z_Construct_UClass_UChaosVehicleWheel();
D_M_J_API UClass* Z_Construct_UClass_UD_M_JWheelRear();
D_M_J_API UClass* Z_Construct_UClass_UD_M_JWheelRear_NoRegister();
UPackage* Z_Construct_UPackage__Script_D_M_J();
// End Cross Module References

// Begin Class UD_M_JWheelRear
void UD_M_JWheelRear::StaticRegisterNativesUD_M_JWheelRear()
{
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(UD_M_JWheelRear);
UClass* Z_Construct_UClass_UD_M_JWheelRear_NoRegister()
{
	return UD_M_JWheelRear::StaticClass();
}
struct Z_Construct_UClass_UD_M_JWheelRear_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n *  Base rear wheel definition.\n */" },
#endif
		{ "IncludePath", "D_M_JWheelRear.h" },
		{ "ModuleRelativePath", "D_M_JWheelRear.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Base rear wheel definition." },
#endif
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UD_M_JWheelRear>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_UD_M_JWheelRear_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UChaosVehicleWheel,
	(UObject* (*)())Z_Construct_UPackage__Script_D_M_J,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UD_M_JWheelRear_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UD_M_JWheelRear_Statics::ClassParams = {
	&UD_M_JWheelRear::StaticClass,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	0,
	0,
	0x008000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UD_M_JWheelRear_Statics::Class_MetaDataParams), Z_Construct_UClass_UD_M_JWheelRear_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_UD_M_JWheelRear()
{
	if (!Z_Registration_Info_UClass_UD_M_JWheelRear.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UD_M_JWheelRear.OuterSingleton, Z_Construct_UClass_UD_M_JWheelRear_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UD_M_JWheelRear.OuterSingleton;
}
template<> D_M_J_API UClass* StaticClass<UD_M_JWheelRear>()
{
	return UD_M_JWheelRear::StaticClass();
}
DEFINE_VTABLE_PTR_HELPER_CTOR(UD_M_JWheelRear);
UD_M_JWheelRear::~UD_M_JWheelRear() {}
// End Class UD_M_JWheelRear

// Begin Registration
struct Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JWheelRear_h_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UD_M_JWheelRear, UD_M_JWheelRear::StaticClass, TEXT("UD_M_JWheelRear"), &Z_Registration_Info_UClass_UD_M_JWheelRear, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UD_M_JWheelRear), 695046512U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JWheelRear_h_1848726470(TEXT("/Script/D_M_J"),
	Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JWheelRear_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JWheelRear_h_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
