#pragma once

#include <dependencies/includes.h>

namespace classes
{
	class c_entry;
	class c_entity;

	class c_entry
	{
	public:
		std::uint64_t m_address = { 0 };
		std::vector<c_entry> m_entry {};
		data::_vector3 m_vel {};

		auto get( ) -> vi;
	};

	class c_entity : public classes::c_entry
	{
	public:
		int m_health { };
		int m_max_health { };
		int m_shield {};
		int m_max_shield { };
		std::int8_t m_team { };
		data::_vector3 m_origin { };
		std::string m_name {};

		auto localplayer( ) -> classes::c_entity;
		auto get( int ix ) -> classes::c_entity;
		auto team( ) -> int;
		auto pos( ) -> data::_vector2;
		auto bone_pos( data::e_bone_type bone ) -> data::_vector3;
		auto player_names( ) -> std::string;

	};
}