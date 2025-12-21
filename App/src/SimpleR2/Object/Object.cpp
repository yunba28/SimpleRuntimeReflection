#include "Object/Object.hpp"
#include "Reflection/Class.hpp"

namespace SR2
{
	bool Object::IsA(const Class* _CheckBaseClass, bool _bIgnoreBase) const
	{
		assert(GetClass());
		return GetClass()->IsChildOf(_CheckBaseClass, _bIgnoreBase);
	}
}
