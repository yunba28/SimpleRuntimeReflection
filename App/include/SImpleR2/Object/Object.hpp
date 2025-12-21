#pragma once
#include "SimpleR2/Common/SimpleR2Fwd.hpp"

namespace SR2
{
	/*
	* This class is the base class for SimpleRuntimeReflection.
	* Classes inheriting from Object are registered for reflection
	* by using the DECLARE_CLASS macro and the DECLARE_CLASS_ROOT macro.
	*/
	class Object
	{
	public:

		friend struct ObjectUtility;

		Object() = default;
		virtual ~Object() = 0;

	public:

		Class* GetClass()const { return ActualClass; }

		bool IsA(const Class* _CheckBaseClass, bool _bIgnoreBase = false)const;
		template<class T>
		bool IsA(bool _bIgnoreBase = false)const
		{
			return IsA(T::StaticClass(), _bIgnoreBase);
		}

	private:

		Class* ActualClass{ nullptr };

	};

	inline Object::~Object() {}
}
