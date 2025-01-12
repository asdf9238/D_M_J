// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "D_M_J/D_M_JSportsWheelFront.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeD_M_JSportsWheelFront() {}

// Begin Cross Module References
D_M_J_API UClass* Z_Construct_UClass_UD_M_JSportsWheelFront();
D_M_J_API UClass* Z_Construct_UClass_UD_M_JSportsWheelFront_NoRegister();
D_M_J_API UClass* Z_Construct_UClass_UD_M_JWheelFront();
UPackage* Z_Construct_UPackage__Script_D_M_J();
// End Cross Module References

// Begin Class UD_M_JSportsWheelFront
void UD_M_JSportsWheelFront::StaticRegisterNativesUD_M_JSportsWheelFront()
{
}
IMPLEMENT_CLASS_NO_AUTO_REGISTRATION(UD_M_JSportsWheelFront);
UClass* Z_Construct_UClass_UD_M_JSportsWheelFront_NoRegister()
{
	return UD_M_JSportsWheelFront::StaticClass();
}
struct Z_Construct_UClass_UD_M_JSportsWheelFront_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n *  Front wheel definition for Sports Car.\n */" },
#endif
		{ "IncludePath", "D_M_JSportsWheelFront.h" },
		{ "ModuleRelativePath", "D_M_JSportsWheelFront.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Front wheel definition for Sports Car." },
#endif
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UD_M_JSportsWheelFront>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_UD_M_JSportsWheelFront_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UD_M_JWheelFront,
	(UObject* (*)())Z_Construct_UPackage__Script_D_M_J,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UD_M_JSportsWheelFront_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UD_M_JSportsWheelFront_Statics::ClassParams = {
	&UD_M_JSportsWheelFront::StaticClass,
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
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UD_M_JSportsWheelFront_Statics::Class_MetaDataParams), Z_Construct_UClass_UD_M_JSportsWheelFront_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_UD_M_JSportsWheelFront()
{
	if (!Z_Registration_Info_UClass_UD_M_JSportsWheelFront.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UD_M_JSportsWheelFront.OuterSingleton, Z_Construct_UClass_UD_M_JSportsWheelFront_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UD_M_JSportsWheelFront.OuterSingleton;
}
template<> D_M_J_API UClass* StaticClass<UD_M_JSportsWheelFront>()
{
	return UD_M_JSportsWheelFront::StaticClass();
}
DEFINE_VTABLE_PTR_HELPER_CTOR(UD_M_JSportsWheelFront);
UD_M_JSportsWheelFront::~UD_M_JSportsWheelFront() {}
// End Class UD_M_JSportsWheelFront

// Begin Registration
struct Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JSportsWheelFront_h_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UD_M_JSportsWheelFront, UD_M_JSportsWheelFront::StaticClass, TEXT("UD_M_JSportsWheelFront"), &Z_Registration_Info_UClass_UD_M_JSportsWheelFront, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UD_M_JSportsWheelFront), 3478726263U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JSportsWheelFront_h_2036126207(TEXT("/Script/D_M_J"),
	Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JSportsWheelFront_h_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Unreal_D_M_J_Project_D_M_J_Source_D_M_J_D_M_JSportsWheelFront_h_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// End Registration
PRAGMA_ENABLE_DEPRECATION_WARNINGS
