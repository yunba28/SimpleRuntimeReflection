#include "SimpleR2/Interface/Interface.hpp"

namespace SR2
{
	void Interface::ImplementTo(Class* _TargetClass, Class* _InterfaceClass)
	{
		assert(_TargetClass, _InterfaceClass);
		if(_TargetClass->IsDescendantOfRoot(Interface::StaticClass()))
		{
			assert(!"An Interface cannot be embedded within another Interface.");
		}
		_TargetClass->ImplementInterface(_InterfaceClass);
	}
}
