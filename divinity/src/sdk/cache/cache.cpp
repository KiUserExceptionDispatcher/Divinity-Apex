#include "cache.h"

auto c_cache::update( ) -> bool
{
    std::vector<classes::c_entity> temp { };

    auto local_addr = device->read<std::uint64_t>( device->m_base_address + offsets::local_player );
    if ( !local_addr ) return false;

    m_local.m_address = local_addr;
    m_local.m_health = device->read<int>( local_addr + offsets::m_i_health );
    if ( m_local.m_health <= 0 ) return false;

    m_local.m_max_health = device->read<int>( local_addr + offsets::m_i_max_health );
    m_local.m_team = device->read<std::int8_t>( local_addr + offsets::m_i_team_num );
    m_local.m_origin = device->read<data::_vector3>( local_addr + offsets::m_vec_abs_origin );

    for ( int i = 0; i < 15000; i++ )
    {
        auto addr = device->read<std::uint64_t>( device->m_base_address + offsets::entity_list + ( i * 0x20 ) );
        if ( !addr )              continue;
        if ( addr == local_addr ) continue;

        auto class_ptr = device->read<std::uint64_t>( addr + 0x470 );
        if ( !class_ptr ) continue;

        char buffer [ 128 ] = { 0 };
        device->read_physical_memory( class_ptr , buffer , sizeof( buffer ) );
        std::string class_name( buffer );

        if ( class_name.find( "npc_dummie" ) == std::string::npos &&
            class_name.find( "player" ) == std::string::npos )
            continue;

        classes::c_entity entity { };
        entity.m_address = addr;
        entity.m_health = device->read<int>( addr + offsets::m_i_health );
        entity.m_max_health = device->read<int>( addr + offsets::m_i_max_health );
        entity.m_team = device->read<std::int8_t>( addr + offsets::m_i_team_num );
        entity.m_origin = device->read<data::_vector3>( addr + offsets::m_vec_abs_origin );
        entity.m_shield = device->read<int>( addr + offsets::m_shield_health );
        entity.m_max_shield = device->read<int>( addr + offsets::m_shield_health_max );
        entity.m_name = entity.player_names( );

        if ( entity.m_health <= 0 )            continue;
        if ( entity.m_team == m_local.m_team ) continue;

        temp.emplace_back( entity );
    }

    {
        std::lock_guard<std::mutex> lock( m_mutex );
        m_players = temp;
    }

    return true;
}

auto c_cache::get( ) -> void
{
    while ( true )
    {
        this->update( );
       // std::this_thread::sleep_for( std::chrono::milliseconds( 10 ) );
    }
}