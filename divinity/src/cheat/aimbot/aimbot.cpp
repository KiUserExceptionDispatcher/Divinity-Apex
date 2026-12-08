#include "aimbot.h"
#include <dependencies/includes.h>

auto aimbot::get( ) -> void
{
    while ( true )
    {
        std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );
        if ( !global::aimbot::enabled )
            continue;

        if ( !( GetAsyncKeyState( VK_RBUTTON ) & 0x8000 ) )
            continue;

        std::lock_guard<std::mutex> lock( cache->m_mutex );
        if ( !cache->m_local.m_address )
            continue;

        float closest_distance = FLT_MAX;
        data::_vector2 best_screen_pos = { 0, 0, 0 };
        bool found_target = false;

        int width = GetSystemMetrics( SM_CXSCREEN );
        int height = GetSystemMetrics( SM_CYSCREEN );
        float center_x = width / 2.0f;
        float center_y = height / 2.0f;

        for ( auto & entity : cache->m_players )
        {
            if ( !entity.m_address ) continue;
            if ( entity.m_health <= 0 ) continue;
            if ( entity.m_team == cache->m_local.m_team ) continue;

            data::_vector3 head_pos = entity.bone_pos( data::e_bone_type::head );
            if ( head_pos.is_zero( ) ) continue;

            data::_vector2 screen_pos = data::world_to_screen( head_pos );
            if ( screen_pos.is_zero( ) ) continue;

            float dx = screen_pos.x - center_x;
            float dy = screen_pos.y - center_y;
            float dist = sqrtf( dx * dx + dy * dy );

            if ( dist < global::aimbot::fov && dist < closest_distance )
            {
                closest_distance = dist;
                best_screen_pos = screen_pos;
                found_target = true;
            }
        }

        if ( found_target )
        {
            float delta_x = ( best_screen_pos.x - center_x ) / global::aimbot::smoothness;
            float delta_y = ( best_screen_pos.y - center_y ) / global::aimbot::smoothness;
           
            if ( delta_y < 0 ) delta_y /= 1.5f;
            device->move_mouse( static_cast< LONG >( delta_x ) , static_cast< LONG >( delta_y ) );
        }
    }
}