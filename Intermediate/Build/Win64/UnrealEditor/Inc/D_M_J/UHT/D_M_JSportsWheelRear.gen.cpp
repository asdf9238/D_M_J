// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "D_M_J/D_M_JSportsWheelRear.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeD_M_JSportsWheelRear() {}

// Begin Cross Module References
D_M_J_API UClass* Z_Construct_UClass_UD_M_JSportsWheelRear();
D_M_J_API UClass* Z_Construct_UClass_UD_M_JSportsWheelRear_NoRegister();
D_M_J_API UClass* Z_Construct_UClass_UD_M_JWheelRear();
UPackage* Z_Construct_UPackage__Script_D_M_J();
// End Cross Module References

// Begin Class UD_M_JSportsWheelRear
void UD_M_JSportsWheelRear::StaticRegisterNativesUD_M_JSportsWheelRear()
{
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(UD_M_JSportsWheelRear);
UClass* Z_Construct_UClass_UD_M_JSportsWheelRear_NoRegister()
{
	return UD_M_JSportsWheelRear::StaticClass();
}
struct Z_Construct_UClass_UD_M_JSportsWheelRear_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n *  Rear wheel definition for Sports Car.\n */" },
#endif
		{ "IncludePath", "D_M_JSportsWheelRear.h" },
		{ "ModuleRelativePath", "D_M_JSportsWheelRear.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Rear wheel definition for Sports Car." },
#endif
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UD_M_JSportsWheelRear>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_UD_M_JSportsWheelRear_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UD_M_JWheelRear,
	(UObject* (*)())Z_Construct_UPackage__Script_D_M_J,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UD_M_JSportsWheelRear_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UD_M_JSportsWheelRear_Statics::ClassParams = {
	&UD_M_JSportsWheelRear::StaticClass,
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
	0x009000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UD_M_JSportsWheelRear_Statics::Class_MetaDataParams), Z_Construct_UClass_UD_M_JSportsWheelRear_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_UD_M_JSportsWheelRear()
{
	if (!Z_Registration_Info_UClass_UD_M_JSportsWheelRear.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UD_M_JSportsWheelRear.OuterSingleton, Z_Construct_UClass_UD_M_JSportsWheelRear_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UD_M_JSportsWheelRear.OuterSingleton;
}
template<> D_M_J_API UClass* StaticClass<UD_M_JSportsWheelRear>()
{
	return UD_M_JSportsWheelRear::StaticClass();
}
DEFINE_VTABLE_PTR_HELPER_CTOR(UD_M_JSportsWheelRear);
UD_M_JSportsWheelRear::~UD_M_JSportsWheelRear() {}
// End Class UD_M_JSportsWheelRear

// Begin Registration
struct Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JSportsWheelRear_h_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UD_M_JSportsWheelRear, UD_M_JSportsWheelRear::StaticClass, TEXT("UD_M_JSportsWheelRear"), &Z_Registration_Info_UClass_UD_M_JSportsWheelRear, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UD_M_JSportsWheelRear), 2830443741U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JSportsWheelRear_h_657663741(TEXT("/Script/D_M_J"),
	Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JSportsWheelRear_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JSportsWheelRear_h_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
