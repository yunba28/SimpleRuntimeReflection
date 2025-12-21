#pragma once
#include <Siv3D/String.hpp>

// foward declare
namespace s3d
{
	template <class Type, class Allocator> class Array;
	class RegExp;
}

namespace SR2
{
	struct NameNone_t {};
	constexpr NameNone_t NameNone{};

	class Name final
	{
	public:

		using string_type = s3d::String;
		using traits_type = typename string_type::traits_type;
		using allocator_type = typename string_type::allocator_type;
		using value_type = typename string_type::value_type;
		using size_type = typename string_type::size_type;
		using difference_type = typename string_type::difference_type;
		using pointer = typename string_type::pointer;
		using const_pointer = typename string_type::const_pointer;
		using reference = typename string_type::reference;
		using const_reference = typename string_type::const_reference;
		using iterator = typename string_type::iterator;
		using const_iterator = typename string_type::const_iterator;
		using reverse_iterator = typename string_type::reverse_iterator;
		using const_reverse_iterator = typename string_type::const_reverse_iterator;

		Name() = default;

		Name(const Name&) = default;
		Name(Name&&) = default;

		Name(NameNone_t) :Hash(0ui64) {}

		Name(size_t _Hash) { TrySet(_Hash); }
		Name(size_t _Hash, bool _bIgnoreFind)
		{
			if(_bIgnoreFind)
				Set(_Hash);
			else
				TrySet(_Hash);
		}

		Name(const_pointer _String) { Set(TryRegister(_String)); }
		Name(const string_type& _String) { Set(TryRegister(_String)); }

		Name& operator=(const Name&) = default;
		Name& operator=(Name&&) = default;

		Name& operator=(NameNone_t)
		{
			return Set(0ui64);
		}

		Name& operator=(size_t _Hash)
		{
			return TrySet(_Hash);
		}

		Name& operator=(const_pointer _String)
		{
			return Set(TryRegister(_String));
		}

		Name& operator=(const string_type& _String)
		{
			return Set(TryRegister(_String));
		}

		bool operator==(const Name& _Other)const noexcept
		{
			return GetHash() == _Other.GetHash();
		}

		bool operator==(NameNone_t)const noexcept
		{
			return GetHash() == 0;
		}

		bool operator!=(const Name& _Other)const noexcept
		{
			return !(*this == _Other);
		}

		bool operator!=(NameNone_t)const noexcept
		{
			return GetHash() != 0;
		}

		const string_type& operator*()const { return ToString(); }

	public:

		const string_type& ToString()const;

		size_t GetHash()const { return Hash; }

	private:

		static size_t TryRegister(const string_type& _StringView);

		Name& Set(size_t _NewHash)
		{
			Hash = _NewHash;
			return *this;
		}

		Name& TrySet(size_t _NewHash);

		size_t Hash{ 0ui64 };

	};

	bool GetAllRegisteredName(s3d::Array<Name>& _OutNameList);
	bool GetAllRegisteredNameWithMatch(s3d::Array<Name>& _OutNameList, const s3d::RegExp& _Regex);
}

template<>
struct std::hash<SR2::Name>
{
	size_t operator()(const SR2::Name& _InName)const noexcept
	{
		return _InName.GetHash();
	}
};
