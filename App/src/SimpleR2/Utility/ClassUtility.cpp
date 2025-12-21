#include "SimpleR2/Utility/ClassUtility.hpp"

#include "SimpleR2/Reflection/Class.hpp"

#include <Siv3D/Array.hpp>

namespace SR2
{
	Class* ClassUtility::GetRegisteredClass(Name _className)
	{
		auto& _classTable = Internal::GetClassTableView();
		if (_classTable.contains(_className))
		{
			return _classTable.at(_className);
		}
		return nullptr;
	}

	bool ClassUtility::GetAllRegisteredClass(s3d::Array<Class*>& _OutClasses)
	{
		auto& _classTable = Internal::GetClassTableView();
		_OutClasses.clear();
		_OutClasses.reserve(_classTable.size());
		for (auto& [_name, _class] : _classTable)
		{
			_OutClasses.push_back(_class);
		}
		return _OutClasses.size() > 0;
	}

	bool ClassUtility::GetAllRegisteredClassOf(s3d::Array<Class*>& _OutClasses, Class* _BaseClass, bool _bIgnoreBase)
	{
		auto& _classTable = Internal::GetClassTableView();
		_OutClasses.clear();
		_OutClasses.reserve(_classTable.size());
		for (auto& [_name, _class] : _classTable)
		{
			if (_bIgnoreBase && _class->IsSame(_BaseClass))
				continue;

			if (_class->IsChildOf(_BaseClass))
			{
				_OutClasses.push_back(_class);
			}
		}
		return _OutClasses.size() > 0;
	}

	bool ClassUtility::GetAllRegisteredClassWithInterface(s3d::Array<Class*>& _OutClasses, Class* _InterfaceClass)
	{
		auto& _classTable = Internal::GetClassTableView();
		_OutClasses.clear();
		_OutClasses.reserve(_classTable.size());
		for (auto& [_name, _class] : _classTable)
		{
			if (_class->Implements(_InterfaceClass))
			{
				_OutClasses.push_back(_class);
			}
		}
		return _OutClasses.size() > 0;
	}
}
