#pragma once
#include <dependencies/includes.h>
#include <src/driver/driver.h>

auto classes::c_entity::get( int ix ) -> classes::c_entity
{
	auto list = device->read<classes::c_entity>( device->m_base_address + offsets::entity_list + ( ix * 0x20 ) );
	return classes::c_entity( list );
}

auto classes::c_entity::localplayer( ) -> classes::c_entity
{
	return device->read<classes::c_entity>( device->m_base_address + offsets::local_player );
}

auto classes::c_entity::team( ) -> int
{
	return device->read<int>(this->m_address + offsets::m_i_team_num );
}

auto classes::c_entity::pos( ) -> data::_vector2
{
	return device->read<data::_vector2>( this->m_address + offsets::m_vec_abs_origin );
}

auto classes::c_entity::bone_pos( data::e_bone_type bone_id ) -> data::_vector3
{
    auto model = device->read<std::uint64_t>( this->m_address + offsets::studio_hdr );
    auto studio_hdr = device->read<std::uint64_t>( model + 0x8 );

    auto hitbox_cache = device->read<std::uint16_t>( studio_hdr + 0x34 );
    auto hitbox_array = studio_hdr + ( ( std::uint16_t ) ( hitbox_cache & 0xFFFE ) << ( 4 * ( hitbox_cache & 1 ) ) );

    auto index_cache = device->read<std::uint16_t>( hitbox_array + 0x4 );
    auto hitbox_index = ( ( std::uint16_t ) ( index_cache & 0xFFFE ) << ( 4 * ( index_cache & 1 ) ) );

    auto bone_index = device->read<std::uint16_t>( hitbox_array + hitbox_index + ( static_cast< std::uint64_t >( bone_id ) * 0x20 ) );
    if ( bone_index > 255 ) return { };

    auto bone_array = device->read<std::uintptr_t>( this->m_address + offsets::off_bone_array );
    auto matrix = device->read<data::_matrix3x4>( bone_array + static_cast< std::uint64_t >( bone_index ) * sizeof( data::_matrix3x4 ) );

    auto origin = this->pos( );

    return {
        matrix.m [ 0 ][ 3 ] + origin.x,
        matrix.m [ 1 ][ 3 ] + origin.y,
        matrix.m [ 2 ][ 3 ] + origin.z
    };
}


auto classes::c_entity::player_names( ) -> std::string
{
    auto id = device->read<std::uint64_t>( this->m_address + 0x38 );
    if ( !id ) return "";

    auto name_list = device->read<std::uint64_t>( device->m_base_address + 0x8b26d00 + ( ( id - 1 ) * 24) ); // 0x8b26d00 = namelist
    if ( !name_list ) return "";

    char name [ 0x100 ];
    name [ sizeof( name ) - 1 ] = '\0';
    if ( !device->read_physical_memory( name_list , name , sizeof( name ) - 1 ) )
        return "";

    return name;
}