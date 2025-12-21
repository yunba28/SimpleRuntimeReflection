#pragma once
#include "Object/Object.hpp"
#include "Reflection/Class.hpp"
#include "Reflection/ClassMacros.hpp"

namespace SR2
{
	class Interface : public Object
	{
		DECLARE_CLASS_ROOT(Interface)
	public:

		static void ImplementTo(Class* _TargetClass, Class* _InterfaceClass);

	};
}
