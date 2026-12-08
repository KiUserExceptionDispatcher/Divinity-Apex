#pragma once

#include <dependencies/includes.h>
#include <d3d11.h>
#include <dxgi.h>
#include <dwmapi.h>
#include "font/font.h"
#include <src/utility/global/global.h>
#include <src/cheat/esp/esp.hpp>

inline ID3D11Device * d3d_device = nullptr;
inline ID3D11DeviceContext * d3d_device_ctx = nullptr;
inline IDXGISwapChain * d3d_swap_chain = nullptr;
inline ID3D11RenderTargetView * d3d_render_target = nullptr;
inline HWND window_handle = nullptr;

inline bool show_menu = false;
inline bool insert_was_down = false;

using namespace ImGui;


namespace overlay {
    class c_overlay {
    public:
        auto setup( ) -> bool
        {
            WNDCLASSEXA wcex = {};
            wcex.cbSize = sizeof( WNDCLASSEXA );
            wcex.style = CS_HREDRAW | CS_VREDRAW;
            wcex.lpfnWndProc = DefWindowProcA;
            wcex.hInstance = GetModuleHandleA( nullptr );
            wcex.lpszClassName = "OverlayClass";
            RegisterClassExA( &wcex );

            RECT desktop;
            GetWindowRect( GetDesktopWindow( ) , &desktop );

            window_handle = CreateWindowExA(
                WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_TOOLWINDOW ,
                "OverlayClass" , "Overlay" , WS_POPUP ,
                desktop.left , desktop.top ,
                desktop.right - desktop.left ,
                desktop.bottom - desktop.top ,
                nullptr , nullptr , GetModuleHandleA( nullptr ) , nullptr );

            SetLayeredWindowAttributes( window_handle , RGB( 0 , 0 , 0 ) , 255 , LWA_ALPHA );
            MARGINS margin = { -1,-1,-1,-1 };
            DwmExtendFrameIntoClientArea( window_handle , &margin );
            ShowWindow( window_handle , SW_SHOW );
            UpdateWindow( window_handle );

            init_imgui( );
            return true;
        }

        auto init_imgui( ) -> bool
        {
            DXGI_SWAP_CHAIN_DESC desc = {};
            desc.BufferCount = 2;
            desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
            desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
            desc.OutputWindow = window_handle;
            desc.SampleDesc.Count = 1;
            desc.Windowed = TRUE;
            desc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

            D3D_FEATURE_LEVEL featureLevel;
            const D3D_FEATURE_LEVEL featureArray [ 1 ] = { D3D_FEATURE_LEVEL_11_0 };
            D3D11CreateDeviceAndSwapChain( nullptr , D3D_DRIVER_TYPE_HARDWARE , nullptr , 0 ,
                featureArray , 1 , D3D11_SDK_VERSION , &desc ,
                &d3d_swap_chain , &d3d_device , &featureLevel , &d3d_device_ctx );

            ID3D11Texture2D * backBuffer = nullptr;
            d3d_swap_chain->GetBuffer( 0 , IID_PPV_ARGS( &backBuffer ) );
            d3d_device->CreateRenderTargetView( backBuffer , NULL , &d3d_render_target );
            backBuffer->Release( );

            IMGUI_CHECKVERSION( );
            ImGui::CreateContext( );
            ImGuiIO & io = ImGui::GetIO( );
            io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

            ImFontConfig cfg;
            cfg.FontLoaderFlags = ImGuiFreeTypeBuilderFlags_NoHinting | ImGuiFreeTypeBuilderFlags_LightHinting | ImGuiFreeTypeBuilderFlags_LoadColor;

            ImFont * inter = io.Fonts->AddFontFromMemoryTTF( inter_bold_data , sizeof( inter_bold_data ) , 13.3f , &cfg , io.Fonts->GetGlyphRangesJapanese( ) );
            io.FontDefault = inter;
      
            ImGui_ImplWin32_Init( window_handle );
            ImGui_ImplDX11_Init( d3d_device , d3d_device_ctx );

            return true;
        }

        auto overlay( ) -> bool
        {
            MSG msg = { NULL };
            while ( msg.message != WM_QUIT )
            {
                UpdateWindow( window_handle );
                ShowWindow( window_handle , SW_SHOW );

                if ( PeekMessageA( &msg , NULL , 0 , 0 , PM_REMOVE ) )
                {
                    TranslateMessage( &msg );
                    DispatchMessage( &msg );
                }

                ImGuiIO & io = ImGui::GetIO( );
                io.DeltaTime = 1.0f / 60.0f;

                
                POINT p;
                GetCursorPos( &p );
                io.MousePos.x = static_cast< float >( p.x );
                io.MousePos.y = static_cast< float >( p.y );
                io.MouseDown [ 0 ] = ( GetAsyncKeyState( VK_LBUTTON ) & 0x8000 ) != 0;

                bool insert_now = ( GetAsyncKeyState( VK_INSERT ) & 0x8000 ) != 0;
                if ( insert_now && !insert_was_down )
                {
                    show_menu = !show_menu;
                    SetWindowLongA( window_handle , GWL_EXSTYLE , show_menu
                        ? ( WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TOOLWINDOW )
                        : ( WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_TOOLWINDOW ) );
                }
                insert_was_down = insert_now;

                this->draw_frame( );
                d3d_swap_chain->Present( 1 , 0 );
            }

            ImGui_ImplDX11_Shutdown( );
            ImGui_ImplWin32_Shutdown( );
            ImGui::DestroyContext( );
            DestroyWindow( window_handle );
            return true;
        }

        auto draw_frame( ) -> void
        {
            ImGui_ImplDX11_NewFrame( );
            ImGui_ImplWin32_NewFrame( );
            ImGui::NewFrame( );

            

            if ( show_menu )
            {
                ImGui::SetNextWindowSize( ImVec2( 800 , 500 ) , ImGuiCond_FirstUseEver );
                if ( ImGui::Begin( "divinity" , nullptr , ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize ) )
                {
                    float sidebar_width = 120.0f;

                    ImGui::BeginChild( "##sidebar" , ImVec2( sidebar_width , 0 ) , true );
                    const char * tabs [ ] = { "combat", "visuals", "world", "misc" };
                    static int selected_tab = 0;

                    for ( int i = 0; i < 4; i++ )
                    {
                        bool is_selected = ( selected_tab == i );
                        if ( is_selected ) ImGui::PushStyleColor( ImGuiCol_Text , ImVec4( 1.0f , 1.0f , 1.0f , 1.00f ) );
                        ImGui::SetCursorPosX( ( sidebar_width - 90.0f ) * 0.5f ); // Center the button in sidebar
                        if ( ImGui::Selectable( tabs [ i ] , is_selected , 0 , ImVec2( 90 , 18 ) ) )
                            selected_tab = i;

                        if ( is_selected ) ImGui::PopStyleColor( );
                    }
                    ImGui::EndChild( );

                    ImGui::SameLine( );

                    ImGui::BeginChild( "##content" , ImVec2( 0 , 0 ) , true );

                    ImGui::Text( "features > %s" , tabs [ selected_tab ] );
                    ImGui::Separator( );
                    ImGui::Spacing( );

                    if ( selected_tab == 0 )
                    {
                        ImGui::Columns( 2 , "##combat_columns" , false );
                        {
                            ImGui::BeginChild( "##combat_left" , ImVec2( 0 , 0 ) , true );

                            static bool enable_aimbot = true;
                            static bool prediction = false;
                            static float smoothing = 6.9f;
                            static float fov_size = 81.4f;
                            static bool fov_circle = true;
                            static bool line = true;
                            static bool dot = false;
                            static bool hitsound = true;

                            ImGui::Checkbox( "enabled" , &global::aimbot::enabled );
                            ImGui::Checkbox( "prediction" , &prediction );

                            ImGui::Spacing( );

                            ImGui::PushItemWidth( -FLT_MIN );
                            ImGui::SliderFloat( "##smoothing" , &global::aimbot::smoothness , 0.0f , 20.0f , "%.1f" );
                            ImGui::SameLine( ); ImGui::Text( "smoothing" );

                            ImGui::SliderFloat( "##fov_size" , &global::aimbot::fov , 0.0f , 180.0f , "%.1f" );
                            ImGui::SameLine( ); ImGui::Text( "fov" );
                            ImGui::PopItemWidth( );

                            ImGui::Spacing( );

                            ImGui::Checkbox( "fov circle" , &fov_circle );
                            ImGui::Checkbox( "line" , &line );
                            ImGui::Checkbox( "dot" , &dot );
                            ImGui::Checkbox( "hitsound" , &hitsound );

                            ImGui::Spacing( );

                            const char * hitboxes [ ] = { "Head", "Chest", "Pelvis" };
                            static int selected_hitbox = 0;
                            ImGui::PushItemWidth( 120 );
                            if ( ImGui::BeginCombo( "##hitbox" , hitboxes [ selected_hitbox ] ) )
                            {
                                for ( int n = 0; n < IM_ARRAYSIZE( hitboxes ); n++ )
                                {
                                    bool is_selected = ( selected_hitbox == n );
                                    if ( ImGui::Selectable( hitboxes [ n ] , is_selected ) )
                                        selected_hitbox = n;
                                    if ( is_selected )
                                        ImGui::SetItemDefaultFocus( );
                                }
                                ImGui::EndCombo( );
                            }
                            ImGui::PopItemWidth( );
                            ImGui::SameLine( ); ImGui::Text( "hitbox" );

                            const char * aimkeys [ ] = { "Mouse 1", "Mouse 2", "Alt" };
                            static int selected_aimkey = 0;
                            ImGui::PushItemWidth( 120 );
                            if ( ImGui::BeginCombo( "##aimkey" , aimkeys [ selected_aimkey ] ) )
                            {
                                for ( int n = 0; n < IM_ARRAYSIZE( aimkeys ); n++ )
                                {
                                    bool is_selected = ( selected_aimkey == n );
                                    if ( ImGui::Selectable( aimkeys [ n ] , is_selected ) )
                                        selected_aimkey = n;
                                    if ( is_selected )
                                        ImGui::SetItemDefaultFocus( );
                                }
                                ImGui::EndCombo( );
                            }
                            ImGui::PopItemWidth( );
                            ImGui::SameLine( ); ImGui::Text( "aimkey" );

                            ImGui::EndChild( );
                        }

                        ImGui::NextColumn( );

                        // Right Column
                        {
                            ImGui::BeginChild( "##combat_right" , ImVec2( 0 , 0 ) , true );

                            static bool enable_triggerbot = true;
                            static bool shotgun_only = true;
                            static float triggerbot_delay = 14.5f;

                            ImGui::Checkbox( "enable triggerbot" , &enable_triggerbot );
                            ImGui::Checkbox( "shotgun only" , &shotgun_only );

                            ImGui::Spacing( );

                            ImGui::PushItemWidth( -FLT_MIN );
                            ImGui::SliderFloat( "##triggerbot_delay" , &triggerbot_delay , 0.0f , 100.0f , "%.1f ms" );
                            ImGui::SameLine( ); ImGui::Text( "triggerbot delay" );
                            ImGui::PopItemWidth( );

                            ImGui::EndChild( );
                        }

                        ImGui::Columns( 1 );
                    }
                    else if ( selected_tab == 1 )
                    {
                        ImGui::Columns( 2 , "##combat_columns" , false );
                        {
                            ImGui::BeginChild( "##esp_left" , ImVec2( 0 , 0 ) , true );

                            ImGui::Checkbox( "draw" , &global::esp::draw );

                            ImGui::Checkbox( "box" , &global::esp::box );
                            ImGui::Checkbox( "health bar" , &global::esp::health_bar );
                            ImGui::Checkbox( "shield bar" , &global::esp::shield );
                            ImGui::Checkbox( "glow" , &global::esp::glow );
                            ImGui::Checkbox( "name" , &global::esp::name );

                            ImGui::Checkbox( "skeleton" , &global::esp::skeleton );


                            ImGui::EndChild( );
                        }

                        ImGui::NextColumn( );

                        {
                            ImGui::BeginChild( "##esp_right" , ImVec2( 0 , 0 ) , true );



                            ImGui::EndChild( );
                        }

                        ImGui::Columns( 1 );
                    }
                    else if ( selected_tab == 2 )
                    {
                        ImGui::Columns( 2 , "##misc_columns" , false );
                        {
                            ImGui::BeginChild( "##misc_left" , ImVec2( 0 , 0 ) , true );

                            ImGui::Checkbox( "fov changer" , &global::misc::fov_changer );
                            ImGui::SliderFloat( "fov" , &global::misc::fov , 1.0f , 100.0f );


                            ImGui::EndChild( );
                        }

                        ImGui::NextColumn( );
                        {
                            ImGui::BeginChild( "##misc_right" , ImVec2( 0 , 0 ) , true );

                            

                            ImGui::EndChild( );
                        }

                        ImGui::Columns( 1 );
                    }

                    ImGui::EndChild( );
                }
            }
                    ImGui::EndChild( );
                
                ImGui::End( );
            
         
            esp::get( );

            ImGui::Render( );
            const float cc [ 4 ] = { 0.f, 0.f, 0.f, 0.f };
            d3d_device_ctx->OMSetRenderTargets( 1 , &d3d_render_target , nullptr );
            d3d_device_ctx->ClearRenderTargetView( d3d_render_target , cc );
            ImGui_ImplDX11_RenderDrawData( ImGui::GetDrawData( ) );
        }
    };
}

inline overlay::c_overlay * g_overlay = new overlay::c_overlay( );
