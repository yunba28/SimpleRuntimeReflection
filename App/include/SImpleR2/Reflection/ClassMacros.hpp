#pragma once
#include "SimpleR2/Utility/UtilityMacros.hpp"

#define DECLARE_CLASS_ROOT(_TargetClass)\
class _TargetClass##Register : public SR2::ClassRegister<_TargetClass>{\
public:\
	_TargetClass##Register()\
		: SR2::ClassRegister<_TargetClass>(SR2_NAMEOF(_TargetClass))\
	{}\
};\
inline static const _TargetClass##Register _TargetClass##Registered{};\
public:\
typedef _TargetClass ThisClass;\
typedef _TargetClass RootClass;\
static SR2::Class* StaticClass(){return SR2::StaticClass<_TargetClass>();}\
static SR2::Name StaticClassName(){return SR2::StaticClass<_TargetClass>()->GetName();}

#define DECLARE_CLASS(_TargetClass, _SuperClass)\
class _TargetClass##Register : public SR2::ClassRegister<_TargetClass>{\
public:\
	_TargetClass##Register()\
		: SR2::ClassRegister<_TargetClass>(\
			std::is_base_of<_SuperClass,_TargetClass>{},\
			SR2_NAMEOF(_TargetClass))\
	{}\
};\
inline static const _TargetClass##Register _TargetClass##Registered{};\
public:\
typedef _TargetClass ThisClass;\
typedef _SuperClass Super;\
static SR2::Class* StaticClass(){return SR2::StaticClass<_TargetClass>();}\
static SR2::Name StaticClassName(){return SR2::StaticClass<_TargetClass>()->GetName();}
