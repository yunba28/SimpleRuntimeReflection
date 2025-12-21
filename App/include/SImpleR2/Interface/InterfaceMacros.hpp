#pragma once

#define DECLARE_INTERFACE(_TargetInterface)\
private:\
class _TargetInterface##_Interface : public SR2::Interface{\
	DECLARE_CLASS(_TargetInterface##_Interface, Interface)\
};\
public:\
static SR2::Class* StaticClass(){return _TargetInterface##_Interface::StaticClass();}\
static SR2::Name StaticClassName(){return _TargetInterface##_Interface::StaticClass()->GetName();}

#define IMPLEMENT_INTERFACE(_InterfaceToAdd)\
private:\
struct _InterfaceToAdd##Implementer{\
	_InterfaceToAdd##Implementer(){SR2::Interface::ImplementTo(ThisClass::StaticClass(),_InterfaceToAdd::StaticClass());}\
};inline static const _InterfaceToAdd##Implementer _InterfaceToAdd##Implemented{};
