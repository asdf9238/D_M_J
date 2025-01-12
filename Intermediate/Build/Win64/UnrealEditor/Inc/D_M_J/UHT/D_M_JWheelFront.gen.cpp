// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "D_M_J/D_M_JWheelFront.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeD_M_JWheelFront() {}

// Begin Cross Module References
CHAOSVEHICLES_API UClass* Z_Construct_UClass_UChaosVehicleWheel();
D_M_J_API UClass* Z_Construct_UClass_UD_M_JWheelFront();
D_M_J_API UClass* Z_Construct_UClass_UD_M_JWheelFront_NoRegister();
UPackage* Z_Construct_UPackage__Script_D_M_J();
// End Cross Module References

// Begin Class UD_M_JWheelFront
void UD_M_JWheelFront::StaticRegisterNativesUD_M_JWheelFront()
{
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(UD_M_JWheelFront);
UClass* Z_Construct_UClass_UD_M_JWheelFront_NoRegister()
{
	return UD_M_JWheelFront::StaticClass();
}
struct Z_Construct_UClass_UD_M_JWheelFront_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n *  Base front wheel definition.\n */" },
#endif
		{ "IncludePath", "D_M_JWheelFront.h" },
		{ "ModuleRelativePath", "D_M_JWheelFront.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Base front wheel definition." },
#endif
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UD_M_JWheelFront>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_UD_M_JWheelFront_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UChaosVehicleWheel,
	(UObject* (*)())Z_Construct_UPackage__Script_D_M_J,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UD_M_JWheelFront_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UD_M_JWheelFront_Statics::ClassParams = {
	&UD_M_JWheelFront::StaticClass,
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
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UD_M_JWheelFront_Statics::Class_MetaDataParams), Z_Construct_UClass_UD_M_JWheelFront_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_UD_M_JWheelFront()
{
	if (!Z_Registration_Info_UClass_UD_M_JWheelFront.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UD_M_JWheelFront.OuterSingleton, Z_Construct_UClass_UD_M_JWheelFront_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UD_M_JWheelFront.OuterSingleton;
}
template<> D_M_J_API UClass* StaticClass<UD_M_JWheelFront>()
{
	return UD_M_JWheelFront::StaticClass();
}
DEFINE_VTABLE_PTR_HELPER_CTOR(UD_M_JWheelFront);
UD_M_JWheelFront::~UD_M_JWheelFront() {}
// End Class UD_M_JWheelFront

// Begin Registration
struct Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JWheelFront_h_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UD_M_JWheelFront, UD_M_JWheelFront::StaticClass, TEXT("UD_M_JWheelFront"), &Z_Registration_Info_UClass_UD_M_JWheelFront, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UD_M_JWheelFront), 1711255963U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JWheelFront_h_825111703(TEXT("/Script/D_M_J"),
	Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JWheelFront_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JWheelFront_h_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
