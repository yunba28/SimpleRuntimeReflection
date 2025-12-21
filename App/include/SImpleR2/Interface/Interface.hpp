#pragma once
#include "SimpleR2/Object/Object.hpp"
#include "SimpleR2/Reflection/Class.hpp"
#include "SimpleR2/Reflection/ClassMacros.hpp"

namespace SR2
{
	class Interface : public Object
	{
		DECLARE_CLASS_ROOT(Interface)
	public:
		static void ImplementTo(Class* _TargetClass, Class* _InterfaceClass);
	};
}
