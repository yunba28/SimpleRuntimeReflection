#pragma once
#include "SimpleR2/Common/SimpleR2Fwd.hpp"

// foward declare
namespace s3d
{
	template <class Type, class Allocator> class Array;
}

namespace SR2
{
	struct ClassUtility
	{
		static Class* GetRegisteredClass(Name _ClassName);

		static bool GetAllRegisteredClass(s3d::Array<Class*>& _OutClasses);

		static bool GetAllRegisteredClassOf(s3d::Array<Class*>& _OutClasses, Class* _BaseClass, bool _bIgnoreBase = false);

		static bool GetAllRegisteredClassWithInterface(s3d::Array<Class*>& _OutClasses, Class* _InterfaceClass);
	};
}
