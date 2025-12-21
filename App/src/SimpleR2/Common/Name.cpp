#include "SimpleR2/Common/Name.hpp"

#include <Siv3D/Array.hpp>
#include <Siv3D/HashTable.hpp>
#include <Siv3D/RegExp.hpp>

namespace SR2
{
	namespace Internal
	{
		static s3d::HashTable<size_t, s3d::String>& GetNameTable()
		{
			static s3d::HashTable<size_t, s3d::String> _staticNameTable{ {0ui64,s3d::String{}} };
			return _staticNameTable;
		}
	}

	const Name::string_type& Name::ToString() const
	{
		return Internal::GetNameTable().at(Hash);
	}

	size_t Name::TryRegister(const string_type& _StringView)
	{
		size_t _hash = _StringView.hash();
		Internal::GetNameTable().try_emplace(_hash, String{ _StringView });
		return _hash;
	}

	Name& Name::TrySet(size_t _NewHash)
	{
		return Set(Internal::GetNameTable().contains(_NewHash) ? _NewHash : 0ui64);
	}

	bool GetAllRegisteredName(s3d::Array<Name>& _OutNameList)
	{
		auto& _nameTable = Internal::GetNameTable();

		_OutNameList.clear();
		_OutNameList.reserve(_nameTable.size());

		for (const auto& [_hash, _string] : _nameTable)
		{
			_OutNameList.push_back(Name(_hash, true));
		}

		return _OutNameList.size() > 0;
	}

	bool GetAllRegisteredNameWithMatch(s3d::Array<Name>& _OutNameList, const s3d::RegExp& _Regex)
	{
		auto& _nameTable = Internal::GetNameTable();

		_OutNameList.clear();
		_OutNameList.reserve(_nameTable.size());

		for (const auto& [_hash, _string] : _nameTable)
		{
			if (auto _match = _Regex.search(_string); _match.size() > 1 && _match[1].has_value())
			{
				_OutNameList.push_back(Name(_hash, true));
			}
		}

		return _OutNameList.size() > 0;
	}
}
