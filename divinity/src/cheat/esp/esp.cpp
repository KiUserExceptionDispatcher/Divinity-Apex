#include <dependencies/includes.h>
#include "esp.hpp"
#include <src/utility/global/global.h>
#include "../drawing/drawing.hpp"

auto glow( classes::c_entity & p ) -> void
{
    constexpr int setting_index = 50;

    std::array<std::uint8_t , 4> highlight_bits = { 1, 1, 64, 255 };

    struct color_t { float r , g , b; };
    color_t glow_color = {
        drawing::colors.m_main_color.x,
        drawing::colors.m_main_color.y,
        drawing::colors.m_main_color.z
    };

    auto highlight_settings = device->read<std::uint64_t>( device->m_base_address + 0x692f070 );
    if ( !highlight_settings ) return;

    device->write<int>( p.m_address + offsets::m_highlight_id , setting_index );
    device->write<decltype( highlight_bits )>( highlight_settings + 0x3C * setting_index , highlight_bits );
    device->write<color_t>( highlight_settings + 0x3C * setting_index + 4 , glow_color );
    device->write<int>( p.m_address + offsets::m_glow_wallhack , 1 );
    device->write<int>( p.m_address + offsets::m_glow_enable , 7 );
}

auto esp::get( ) -> void
{
    if ( !global::esp::draw ) return;
    std::lock_guard<std::mutex> lock( cache->m_mutex );

    auto draw_bg = ImGui::GetBackgroundDrawList( );

    for ( auto & p : cache->m_players )
    {
        auto head = data::world_to_screen( p.bone_pos( data::e_bone_type::head ) );
        auto origin = data::world_to_screen( p.m_origin );

        if ( head.x == 0.f && head.y == 0.f ) continue;
        if ( origin.x == 0.f && origin.y == 0.f ) continue;


        float height = origin.y - head.y;
        float width = height / 2.f;

        ImVec2 pos( head.x - width / 2.f , head.y );
        ImVec2 size( width , height );

        if ( global::esp::box )
        {
            drawing::rect( pos , size , ImGui::ColorConvertFloat4ToU32( drawing::colors.m_main_color ) , 1.0f , 0.f );
        }

        if ( global::esp::health_bar )
        {
            ImColor bar_color( drawing::colors.m_main_color );
            drawing::bar( pos , size , p.m_health , p.m_max_health , &bar_color.Value.x , 4.2f , 1.0f , IM_COL32_BLACK );
        }

        if ( global::esp::glow )
        {
            glow( p );
        }

        if ( global::esp::shield )
        {
            ImColor bar_color( drawing::colors.m_main_color );
            if ( !global::esp::health_bar )
            {
                drawing::bar( pos , size , p.m_shield , p.m_max_shield , &bar_color.Value.x , 4.2f , 1.0f , IM_COL32_BLACK );
            }
            else
            {
                drawing::bar( pos , size , p.m_shield , p.m_max_shield , &bar_color.Value.x , 8.2f , 1.0f , IM_COL32_BLACK );
            }
        }

        if ( global::esp::name )
        {
            drawing::text( draw_bg , p.m_name , ImGui::ColorConvertFloat4ToU32( drawing::colors.m_main_color ) , pos , size , 3.2f , helper::sides_t::TOP );
        }

        if ( global::esp::skeleton )
        {
            auto neck = data::world_to_screen( p.bone_pos( data::e_bone_type::neck ) );
            auto upper_chest = data::world_to_screen( p.bone_pos( data::e_bone_type::upper_chest ) );
            auto lower_chest = data::world_to_screen( p.bone_pos( data::e_bone_type::lower_chest ) );
            auto left_shoulder = data::world_to_screen( p.bone_pos( data::e_bone_type::left_shoulder ) );
            auto left_elbow = data::world_to_screen( p.bone_pos( data::e_bone_type::left_elbow ) );
            auto left_hand = data::world_to_screen( p.bone_pos( data::e_bone_type::left_hand ) );
            auto right_shoulder = data::world_to_screen( p.bone_pos( data::e_bone_type::right_shoulder ) );
            auto right_elbow = data::world_to_screen( p.bone_pos( data::e_bone_type::right_elbow ) );
            auto right_hand = data::world_to_screen( p.bone_pos( data::e_bone_type::right_hand ) );

            draw_bg->AddLine(
                ImVec2( head.x , head.y + 5.f ) ,
                ImVec2( neck.x , neck.y ) ,
                ImGui::ColorConvertFloat4ToU32( drawing::colors.m_main_color ) , 1.0f
            );

            draw_bg->AddLine(
                ImVec2( neck.x , neck.y ) ,
                ImVec2( upper_chest.x , upper_chest.y ) ,
                ImGui::ColorConvertFloat4ToU32( drawing::colors.m_main_color ) , 1.0f
            );

            draw_bg->AddLine(
                ImVec2( upper_chest.x , upper_chest.y ) ,
                ImVec2( lower_chest.x , lower_chest.y ) ,
                ImGui::ColorConvertFloat4ToU32( drawing::colors.m_main_color ) , 1.0f
            );

            draw_bg->AddLine(
                ImVec2( neck.x , neck.y ) ,
                ImVec2( left_shoulder.x , left_shoulder.y ) ,
                ImGui::ColorConvertFloat4ToU32( drawing::colors.m_main_color ) , 1.0f);
        }
    }
}