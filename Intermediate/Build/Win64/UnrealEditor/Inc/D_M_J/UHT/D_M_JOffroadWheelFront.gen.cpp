// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "D_M_J/D_M_JOffroadWheelFront.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeD_M_JOffroadWheelFront() {}

// Begin Cross Module References
D_M_J_API UClass* Z_Construct_UClass_UD_M_JOffroadWheelFront();
D_M_J_API UClass* Z_Construct_UClass_UD_M_JOffroadWheelFront_NoRegister();
D_M_J_API UClass* Z_Construct_UClass_UD_M_JWheelFront();
UPackage* Z_Construct_UPackage__Script_D_M_J();
// End Cross Module References

// Begin Class UD_M_JOffroadWheelFront
void UD_M_JOffroadWheelFront::StaticRegisterNativesUD_M_JOffroadWheelFront()
{
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(UD_M_JOffroadWheelFront);
UClass* Z_Construct_UClass_UD_M_JOffroadWheelFront_NoRegister()
{
	return UD_M_JOffroadWheelFront::StaticClass();
}
struct Z_Construct_UClass_UD_M_JOffroadWheelFront_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n *  Front wheel definition for Offroad Car.\n */" },
#endif
		{ "IncludePath", "D_M_JOffroadWheelFront.h" },
		{ "ModuleRelativePath", "D_M_JOffroadWheelFront.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Front wheel definition for Offroad Car." },
#endif
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UD_M_JOffroadWheelFront>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_UD_M_JOffroadWheelFront_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UD_M_JWheelFront,
	(UObject* (*)())Z_Construct_UPackage__Script_D_M_J,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UD_M_JOffroadWheelFront_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UD_M_JOffroadWheelFront_Statics::ClassParams = {
	&UD_M_JOffroadWheelFront::StaticClass,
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
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UD_M_JOffroadWheelFront_Statics::Class_MetaDataParams), Z_Construct_UClass_UD_M_JOffroadWheelFront_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_UD_M_JOffroadWheelFront()
{
	if (!Z_Registration_Info_UClass_UD_M_JOffroadWheelFront.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UD_M_JOffroadWheelFront.OuterSingleton, Z_Construct_UClass_UD_M_JOffroadWheelFront_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UD_M_JOffroadWheelFront.OuterSingleton;
}
template<> D_M_J_API UClass* StaticClass<UD_M_JOffroadWheelFront>()
{
	return UD_M_JOffroadWheelFront::StaticClass();
}
DEFINE_VTABLE_PTR_HELPER_CTOR(UD_M_JOffroadWheelFront);
UD_M_JOffroadWheelFront::~UD_M_JOffroadWheelFront() {}
// End Class UD_M_JOffroadWheelFront

// Begin Registration
struct Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JOffroadWheelFront_h_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UD_M_JOffroadWheelFront, UD_M_JOffroadWheelFront::StaticClass, TEXT("UD_M_JOffroadWheelFront"), &Z_Registration_Info_UClass_UD_M_JOffroadWheelFront, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UD_M_JOffroadWheelFront), 3658385206U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JOffroadWheelFront_h_588916605(TEXT("/Script/D_M_J"),
	Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JOffroadWheelFront_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JOffroadWheelFront_h_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
