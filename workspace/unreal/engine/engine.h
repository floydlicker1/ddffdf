#pragma once
#include <impl/pe/pe.hxx>
#include <dependencies/skcrypt/skcrypter.h>
#define declare_member(type, name, offset) type name() { return *(type*)( (uintptr_t)this + offset ); }
#define declare_member_bit(bit, name, offset) bool name() { return bool( *(char*)((uintptr_t)this + offset) & (1 << bit)); }
#define apply_member(type, name, offset) void name( type val ) { *(type*)((uintptr_t)this + offset) = val; }
#define apply_member_bit(bit, name, offset) void name(bool value) { auto bitfield = *(char*)((uintptr_t)this + offset); bitfield |= (value << bit); *(char*)((uintptr_t)this + offset) = bitfield; }
#define invert_member_bit(bit, name, offset) void name(bool value) { auto bitfield = *(char*)((uintptr_t)this + offset); bitfield &= ~(value << bit); *(char*)((uintptr_t)this + offset) = bitfield; }

namespace sdk {
	class u_function {
	public:
	};

	class u_object {
	public:
		declare_member( std::uintptr_t, vtable, offsets::vtable );
		declare_member( e_object_flags, object_flags, offsets::object_flags );
		declare_member( std::uint32_t, internal_index, offsets::internal_index );
		declare_member( u_object*, class_private, offsets::class_private );
		declare_member( fname, name_private, offsets::name_private );
		declare_member( u_object*, outer_private, offsets::outer_private );

		void process_event( u_function* fn, void* params ) {
			if ( !functions::process_event )
				return;
			using process_event_t = void( __fastcall* )( u_object*, u_function*, void* );
			auto func = reinterpret_cast< process_event_t >( functions::process_event );
			func( this, fn, params );
		}

		static u_object* static_find_object( u_object* fn_class, u_object* outer, const wchar_t* name, bool exact_class ) {
			if ( !functions::static_find_object )
				return nullptr;
			std::wstring_view name_view{ name, std::wcslen( name ) };
			using static_find_object_t = u_object * ( __cdecl* )( u_object*, u_object*, void*, bool );
			auto func = reinterpret_cast< static_find_object_t >( functions::static_find_object );
			return func( fn_class, outer, &name_view, exact_class );
		}

		template <class type>
		static type find_object( const wchar_t* name, u_object* outer = nullptr ) {
			return reinterpret_cast< type >( u_object::static_find_object( nullptr, outer, name, false ) );
		}

		fstring get_object_name( );
		bool object_is_a( u_class* object_class );
	};

	class u_class : public u_object {
	public:
	};

	class u_texture : public u_object {
	public:
	};

	class u_scene_component : public u_object {
	public:
		fvector get_socket_location( fname in_socket_name ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"SceneComponent.GetSocketLocation" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}

			struct {
				fname in_socket_name;
				fvector return_value;
			} params{ in_socket_name };

			this->process_event( function, &params );
			return params.return_value;
		}
	};

	class u_material_interface : public u_object {
	public:
	};

	class u_material_instance : public u_material_interface {
	public:
		declare_member( u_material_interface*, parent, offsets::parent );
	};

	class u_material_instance_dynamic : public u_material_instance {
	public:
		void copy_parameter_overrides( u_material_instance* material_instance ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"MaterialInstanceDynamic.CopyParameterOverrides" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}
			struct { u_material_instance* material_instance; } params{ material_instance };
			this->process_event( function, &params );
		}

		void set_vector_parameter_value( fname parameter_name, flinear_color value ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"MaterialInstanceDynamic.SetVectorParameterValue" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}
			struct { fname parameter_name; flinear_color value; } params{ parameter_name, value };
			this->process_event( function, &params );
		}

		void set_scalar_parameter_value( fname parameter_name, float value ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"MaterialInstanceDynamic.SetScalarParameterValue" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}
			struct { fname parameter_name; float value; } params{ parameter_name, value };
			this->process_event( function, &params );
		}
	};

	class u_material : public u_material_interface {
	public:
		apply_member( e_blend_mode, blend_mode, 0x189 );
		apply_member_bit( 0, b_disable_depth_test, 0x210 );
		invert_member_bit( 0, reset_b_disable_depth_test, 0x210 );
		apply_member_bit( 7, wireframe, 0x228 );
		invert_member_bit( 7, reset_wireframe, 0x228 );
		apply_member_bit( 4, two_sided, 0x1d8 );
		invert_member_bit( 4, reset_two_sided, 0x1d8 );
		apply_member_bit( 4, b_use_emissive_for_dynamic_area_lighting, 0x210 );
	};

	class u_primitive_component : public u_scene_component {
	public:
		void set_custom_depth_stencil_value( int value ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"PrimitiveComponent.SetCustomDepthStencilValue" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}
			struct { int value; } params{ value };
			this->process_event( function, &params );
		}

		void set_render_custom_depth( bool b_value ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"PrimitiveComponent.SetRenderCustomDepth" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}
			struct { bool b_value; } params{ b_value };
			this->process_event( function, &params );
		}

		void set_render_in_main_pass( bool value ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"PrimitiveComponent.SetRenderInMainPass" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}
			struct { bool bValue; } params;
			params.bValue = value;
			this->process_event( function, &params );
		}

		u_material_instance_dynamic* create_dynamic_material_instance( int32_t element_index, u_material_interface* parent, fname optional_name ) {
			static u_function* function = nullptr;
			if ( !function ) {
				auto fn_name = encrypt( L"PrimitiveComponent.CreateDynamicMaterialInstance" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}
			struct {
				int32_t element_index;
				u_material_interface* parent;
				fname optional_name;
				u_material_instance_dynamic* return_value;
			} params{ element_index, parent, optional_name };
			this->process_event( function, &params );
			return params.return_value;
		}

		u_material_interface* get_material( int32_t element_index ) {
			static u_function* function = nullptr;
			if ( !function ) {
				auto fn_name = encrypt( L"PrimitiveComponent.GetMaterial" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}
			struct { int32_t element_index; u_material_interface* return_value; } params{ element_index };
			this->process_event( function, &params );
			return params.return_value;
		}

		void set_material( int32_t element_index, u_material_interface* material ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"PrimitiveComponent.SetMaterial" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}
			struct { int32_t element_index; u_material_interface* material; } params{ element_index, material };
			this->process_event( function, &params );
		}
	};

	class u_mesh_component : public u_primitive_component {
	public:
		tarray<u_material_interface*> get_materials( ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"MeshComponent.GetMaterials" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}
			struct { tarray<u_material_interface*> return_value; } params;
			this->process_event( function, &params );
			return params.return_value;
		}
	};

	class u_skeletal_mesh_component : public u_mesh_component {
	public:
		fvector get_bone_location( const wchar_t* bone_name );
	};

	class a_actor : public u_object {
	public:
		declare_member( u_scene_component*, root_component, offsets::root_component );

		fvector k2_get_actor_location( ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"Actor.K2_GetActorLocation" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}

			if ( !function ) {
				return fvector{ 0.0, 0.0, 0.0 };
			}

			struct {
				fvector return_value;
			} params{ };

			this->process_event( function, &params );
			return params.return_value;
		}

		fvector get_velocity( ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"Actor.GetVelocity" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}

			struct {
				fvector return_value;
			} params{ };

			this->process_event( function, &params );
			return params.return_value;
		}
	};

	class a_building_sm_actor : public a_actor {
	public:
		declare_member( u_mesh_component*, static_mesh_component, 0x7A8 );
	};

	class a_building_container : public a_building_sm_actor {
	public:
		declare_member_bit( 4, b_already_searched, 0xE02 );
	};

	class a_building_weakspot : public a_actor {
	public:
		declare_member_bit( 0, b_hit,    offsets::b_hit );
		declare_member_bit( 2, b_active, offsets::b_active );
	};

	class a_fort_athena_vehicle : public a_actor {
	public:
		bool can_contain_players( ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn = encrypt( L"FortAthenaVehicle.CanContainPlayers" );
				function = find_object<u_function*>( fn.decrypt() ); fn.clear();
			}
			struct { bool r; } p{}; this->process_event( function, &p ); return p.r;
		}
		bool has_driver( ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn = encrypt( L"FortAthenaVehicle.HasDriver" );
				function = find_object<u_function*>( fn.decrypt() ); fn.clear();
			}
			struct { bool r; } p{}; this->process_event( function, &p ); return p.r;
		}

		bool set_vehicle_stencil_highlighted( a_actor* potential_vehicle, bool b_highlighted, int32_t stencil_value_override ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"FortAthenaVehicle.SetVehicleStencilHighlighted" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}
			struct {
				a_actor* potential_vehicle;
				bool b_highlighted;
				int32_t stencil_value_override;
				bool return_value;
			} params{ potential_vehicle, b_highlighted, stencil_value_override };
			this->process_event( function, &params );
			return params.return_value;
		}
	};

	class u_item_definition_base : public u_object {
	public:
		declare_member( ftext, item_name, offsets::item_name );
	};

	struct f_instanced_struct {
		u_object* script_struct;
		void*     struct_memory;
	};

	class u_fort_item_definition : public u_item_definition_base {
	public:
		declare_member( e_fort_item_type, item_type, offsets::item_type );
		declare_member( tarray<f_instanced_struct>, item_data_list, 0x68 );

		e_fort_rarity get_rarity( ) {
			auto game_base = pe::get_game_base();
			if ( !game_base ) return e_fort_rarity::uncommon;
			uintptr_t rarity_struct_ptr = game_base + offsets::rarity_struct;
			auto data_list = item_data_list();
			for ( int i = 0; i < data_list.size(); i++ ) {
				auto& entry = data_list[i];
				if ( reinterpret_cast<uintptr_t>( entry.script_struct ) == rarity_struct_ptr ) {
					if ( !entry.struct_memory ) continue;
					uint8_t r = *reinterpret_cast<uint8_t*>( entry.struct_memory );
					if ( r > static_cast<uint8_t>( e_fort_rarity::mythic ) ) return e_fort_rarity::uncommon;
					return static_cast<e_fort_rarity>( r );
				}
			}
			return e_fort_rarity::uncommon;
		}
	};

	struct f_item_entry {
		uint8_t                 pad_0[0x10];
		u_fort_item_definition* item_definition;
		fguid                   item_entry_id;
		int32_t                 slot_number;
		uint8_t                 pad[0x100];
	};

	struct f_fort_item_entry : f_item_entry {
		int32_t previous_count;
	};

	class a_fort_pickup : public a_actor {
	public:
		declare_member( f_fort_item_entry, primary_pickup_item_entry, offsets::primary_pickup_item_entry );

		u_item_definition_base* get_primary_item_definition( ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn = encrypt( L"FortPickup.GetPrimaryItemDefinition" );
				function = find_object<u_function*>( fn.decrypt() );
				fn.clear();
			}
			if ( !function ) return nullptr;
			struct { u_item_definition_base* return_value; } params{};
			this->process_event( function, &params );
			return params.return_value;
		}
	};

	class u_fort_weapon_item_definition : public u_fort_item_definition {
	public:
	};

	class a_fort_weapon : public a_actor {
	public:
		declare_member( u_fort_weapon_item_definition*, weapon_data, offsets::weapon_data );
		declare_member( tarray<u_skeletal_mesh_component*>, all_weapon_meshes, 0x1028 );

		fvector get_muzzle_location( int pattern_index = 0 ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"FortWeapon.GetMuzzleLocation" );
				function = find_object< u_function* >( fn_name.decrypt() );
				fn_name.clear();
			}
			struct {
				int pattern_index;
				fvector return_value;
			} params{ pattern_index };
			this->process_event( function, &params );
			return params.return_value;
		}

		float projectile_speed( ) {			static u_function* function = 0;
			if ( !function ) {
				auto fn = encrypt( L"FortWeapon.GetProjectileSpeed" );
				function = find_object<u_function*>( fn.decrypt() );
				fn.clear();
			}
			struct { float return_value; } params{};
			this->process_event( function, &params );
			return params.return_value;
		}

		float projectile_gravity( ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn = encrypt( L"FortWeapon.GetProjectileGravityScale" );
				function = find_object<u_function*>( fn.decrypt() );
				fn.clear();
			}
			struct { float return_value; } params{};
			this->process_event( function, &params );
			return params.return_value;
		}
	};

	class a_pawn : public a_actor {
	public:
		declare_member( a_actor*, player_state, offsets::player_state );
		declare_member( a_actor*, controller, offsets::controller );
	};

	class a_character : public a_pawn {
	public:
		declare_member( u_skeletal_mesh_component*, mesh, offsets::mesh );
	};

	class a_fort_pawn : public a_character {
	public:
		declare_member( a_fort_weapon*, current_weapon, offsets::current_weapon );
		declare_member( int32_t, pawn_unique_id, offsets::pawn_unique_id );

		fvector get_velocity( ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn = encrypt( L"Actor.GetVelocity" );
				function = find_object<u_function*>( fn.decrypt() );
				fn.clear();
			}
			struct { fvector return_value; } params{};
			this->process_event( function, &params );
			return params.return_value;
		}

		void server_set_aimbot_detection( bool detected ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn = encrypt( L"FortPlayerPawn.ServerSetAimbotDetection" );
				function = find_object<u_function*>( fn.decrypt() );
				fn.clear();
			}
			struct { bool b_enable_detection; } params{ detected };
			this->process_event( function, &params );
		}

		bool is_dead( ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"FortPawn.IsDead" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );}

			struct {
				bool return_value;
			} params{ };

			this->process_event( function, &params );
			return params.return_value;
		}

		bool is_dbno( ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"FortPawn.IsDBNO" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );}

			struct {
				bool return_value;
			} params{ };

			this->process_event( function, &params );
			return params.return_value;
		}
	};

	class a_fort_player_pawn : public a_fort_pawn {
	public:
		bool is_in_vehicle( ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"FortPlayerPawn.IsInVehicle" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}

			struct {
				bool return_value;
			} params{ };

			this->process_event( function, &params );
			return params.return_value;
		}
	};

	class a_fort_player_pawn_athena : public a_fort_player_pawn {
	public:
		declare_member( a_actor*, current_vehicle, offsets::current_vehicle );
		declare_member( tarray<u_skeletal_mesh_component*>, skeletal_meshes, offsets::skeletal_meshes );
	};

	class a_fort_player_state : public u_object {
	public:
	};

	class a_fort_player_state_zone : public a_fort_player_state {
	public:
	};

	class a_fort_player_state_athena : public a_fort_player_state_zone {
	public:
		declare_member( int, kill_score, offsets::kill_score );
		declare_member( int, team_score_placement, offsets::team_score_placement );
	};

	class a_player_state : public a_fort_player_state_athena {
	public:
		declare_member( a_fort_player_pawn_athena*, pawn_private, offsets::pawn_private );
		declare_member( int32_t, player_id, offsets::player_id );

		fstring get_platform( ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"FortPlayerState.GetPlatform" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );}

			struct {
				fstring return_value;
			} params{ };

			this->process_event( function, &params );
			return params.return_value;
		}
	};

	class a_player_camera_manager : public a_actor {
	public:
		fvector get_camera_location() {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"PlayerCameraManager.GetCameraLocation" );
				function = find_object< u_function* >( fn_name.decrypt() );
				fn_name.clear();
			}

			struct {
				fvector return_value;
			} params{};

			this->process_event( function, &params );
			return params.return_value;
		}

		frotator get_camera_rotation() {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"PlayerCameraManager.GetCameraRotation" );
				function = find_object< u_function* >( fn_name.decrypt() );
				fn_name.clear();
			}

			struct {
				frotator return_value;
			} params{};

			this->process_event( function, &params );
			return params.return_value;
		}
	};

	class a_controller : public a_actor {
	public:
	};

	class a_player_controller : public a_controller {
	public:
		declare_member( a_fort_player_pawn_athena*, acknowledged_pawn, offsets::acknowledged_pawn );
		declare_member( a_player_camera_manager*, player_camera_manager, offsets::player_camera_manager );

		bool was_input_key_just_pressed( fkey key ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"PlayerController.WasInputKeyJustPressed" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}

			struct {
				fkey key;
				bool return_value;
			} params{ key };

			this->process_event( function, &params );
			return params.return_value;
		}

		bool is_input_key_down( fkey key ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"PlayerController.IsInputKeyDown" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}

			struct {
				fkey key;
				bool return_value;
			} params{ key };

			this->process_event( function, &params );
			return params.return_value;
		}

		sdk::fvector2d get_mouse_position( ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"PlayerController.GetMousePosition" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}

			struct {
				float location_x;
				float location_y;
				bool return_value;
			} params;

			this->process_event( function, &params );
			return sdk::fvector2d( params.location_x, params.location_y );
		}

		void set_ignore_look_input( bool new_look_input ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"PlayerController.SetIgnoreLookInput" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}

			struct {
				bool new_look_input;
			} params{ new_look_input };

			this->process_event( function, &params );
		}

		float get_input_axis_key_value( fkey input_axis_key ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"PlayerController.GetInputAxisKeyValue" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}

			struct {
				fkey input_axis_key;
				float return_value;
			} params{ input_axis_key };

			this->process_event( function, &params );
			return params.return_value;
		}

		void weapon_recoil_offset( frotator rotation ) {
			*(frotator*)( (uintptr_t)this + offsets::weapon_recoil_offset ) = rotation;
		}

		bool deproject_screen_position_to_world(
			fvector2d screen_position,
			fvector* world_location,
			fvector* world_direction
		) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"PlayerController.DeprojectScreenPositionToWorld" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}
			struct {
				float screen_x;
				float screen_y;
				fvector world_location;
				fvector world_direction;
				bool return_value;
			} params{
				static_cast<float>( screen_position.m_x ),
				static_cast<float>( screen_position.m_y )
			};
			this->process_event( function, &params );
			if ( world_location )  *world_location  = params.world_location;
			if ( world_direction ) *world_direction = params.world_direction;
			return params.return_value;
		}
	};

	class u_scene_view_state : public u_object {
	public:
	};

	class u_player : public u_object {
	public:
		declare_member( a_player_controller*, player_controller, offsets::player_controller );
	};

	class u_localplayer : public u_player {
	public:
		declare_member( u_game_viewport_client*, viewport_client, offsets::viewport_client );
		declare_member( tarray<u_scene_view_state*>, view_state, offsets::view_state );

		u_scene_view_state* get_view_state( ) {
			return view_state( )[ 1 ];
		}
	};

	class u_game_instance : public u_object {
	public:
		declare_member( tarray<u_localplayer*>, local_players, offsets::local_players );

		u_localplayer* get_local_player( ) {
			return local_players( )[ 0 ];
		}
	};

	class a_game_state_base : public u_object {
	public:
		declare_member( float, server_world_time, offsets::server_world_time );
		declare_member( tarray<a_player_state*>, player_array, offsets::player_array );

		bool is_in_lobby( ) {
			return server_world_time( ) ? false : true;
		}
	};

	class u_level : public u_object {
	public:
		declare_member( tarray<a_actor*>, actors, offsets::actors );
	};

	class u_world : public u_object {
	public:
		declare_member( a_game_state_base*, game_state, offsets::game_state );
		declare_member( u_game_instance*, game_instance, offsets::game_instance );
		declare_member( tarray<u_level*>, levels, offsets::levels );

		template<class T>
		tarray<T> get_actors_of_class( u_class* actor_class );
	};

	class u_game_viewport_client : public u_object {
	public:
		declare_member( u_world*, world, offsets::world );
	};

	class u_engine : public u_object {
	public:
		declare_member( u_game_viewport_client*, game_viewport, offsets::game_viewport );

		static u_engine* get_engine( ) {
			auto game_base = pe::get_game_base();
			if (!game_base)
				return nullptr;
			return *reinterpret_cast< u_engine** >( game_base + offsets::g_engine );
		}
	};

	class u_kismet_system_library : public u_object {
	public:
		double get_game_time_in_seconds( u_object* world_context_object ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"KismetSystemLibrary.GetGameTimeInSeconds" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}

			struct {
				u_object* world_context_object;
				double return_value;
			} params{ world_context_object };

			this->process_event( function, &params );
			return params.return_value;
		}

		void get_component_bounds( u_scene_component* component, fvector* origin, fvector* box_extent, float* sphere_radius ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"KismetSystemLibrary.GetComponentBounds" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}

			struct {
				u_scene_component* component;
				fvector origin;
				fvector box_extent;
				float sphere_radius;
			} params{ component };

			this->process_event( function, &params );
			
			if ( origin ) *origin = params.origin;
			if ( box_extent ) *box_extent = params.box_extent;
			if ( sphere_radius ) *sphere_radius = params.sphere_radius;
		}
	};

	class u_fort_kismet_library : public u_object {
	public:
		bool on_same_team( a_actor* actor_a, a_actor* actor_b ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"FortKismetLibrary.OnSameTeam" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}

			struct {
				a_actor* actor_a;
				a_actor* actor_b;
				bool return_value;
			} params{ actor_a, actor_b };

			this->process_event( function, &params );
			return params.return_value;
		}

		bool check_line_of_sight_to_actor_with_channel( fvector source_pos, a_actor* target, e_collision_channel target_filter_channel, a_actor* source ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"FortKismetLibrary.CheckLineOfSightToActorWithChannel" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}

			struct {
				fvector source_pos;
				a_actor* target;
				e_collision_channel target_filter_channel;
				a_actor* source;
				bool return_value;
			} params{ source_pos,target, target_filter_channel, source };

			this->process_event( function, &params );
			return params.return_value;
		}

		fstring get_human_readable_name( a_actor* actor ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"FortKismetLibrary.GetHumanReadableName" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}

			struct {
				a_actor* actor;
				fstring return_value;
			} params{ actor };

			reinterpret_cast<u_object*>( this )->process_event( function, &params );
			return params.return_value;
		}
	};

	class u_gameplay_statics : public u_object {
	public:
		double get_real_time_seconds( u_object* world_context_object ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"GameplayStatics.GetRealTimeSeconds" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}

			struct {
				u_object* world_context_object;
				double return_value;
			} params{ world_context_object };

			this->process_event( function, &params );
			return params.return_value;
		}

		bool object_is_a( u_object* object, u_object* object_class ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"GameplayStatics.ObjectIsA" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}

			struct {
				u_object* object;
				u_object* object_class;
				bool return_value;
			} params{ object, object_class };

			this->process_event( function, &params );
			return params.return_value;
		}

		template<class T>
		tarray<T> get_all_actors_of_class( u_object* world_context, u_class* actor_class ) {
			static u_function* function = 0;
			if ( !function ) {
				auto fn_name = encrypt( L"GameplayStatics.GetAllActorsOfClass" );
				function = find_object< u_function* >( fn_name.decrypt( ) );
				fn_name.clear( );
			}

			struct {
				u_object*      world_context_object;
				u_class*       actor_class;
				tarray<u_object*> out_actors;
			} params{ world_context, actor_class };

			this->process_event( function, &params );
			return *reinterpret_cast<tarray<T>*>( &params.out_actors );
		}
	};

	template<class T>
	tarray<T> u_world::get_actors_of_class( u_class* actor_class ) {
		return sdk::kismet::g_gameplay_statics->template get_all_actors_of_class<T>( this, actor_class );
	}

	class u_font : public u_object {
	public:
	};

	class u_canvas : public u_object {
	public:
		declare_member( float, clip_x, 0x30 );
		declare_member( float, clip_y, 0x34 );
		declare_member( float, org_x, 0x38 );
		declare_member( float, org_y, 0x3C );
		declare_member( u_texture*, default_texture, 0x70 );

		float width_center( ) { return clip_x( ) / 2.f; }
		float height_center( ) { return clip_y( ) / 2.f; }

		void k2_draw_texture(
			u_texture* render_texture,
			fvector2d screen_position,
			fvector2d screen_size,
			fvector2d coordinate_position,
			fvector2d coordinate_size,
			flinear_color render_color,
			e_blend_mode blend_mode,
			float rotation,
			fvector2d pivot_point
		);

		void k2_draw_text(
			u_font* render_font,
			fstring render_text,
			fvector2d screen_position,
			fvector2d scale,
			flinear_color render_color,
			float kerning,
			flinear_color shadow_color,
			fvector2d shadow_offset,
			bool b_centre_x,
			bool b_centre_y,
			bool b_outlined,
			flinear_color outline_color
		);

		void k2_draw_polygon( u_texture* render_texture, fvector2d screen_position, fvector2d radius, int32_t number_of_sides, flinear_color render_color );
		fvector k2_project( fvector world_location );
		fvector2d k2_text_size( u_font* render_font, fstring render_text, fvector2d scale );
		void k2_draw_line( fvector2d screen_position_a, fvector2d screen_position_b, float thickness, flinear_color render_color );
		fvector k2_deproject( fvector2d screen_position, fvector world_origin, fvector world_direction );
	};

	class u_kismet_string_library : public u_object {
	public:
		fstring concat_str_str( fstring a, fstring b );
		bool contains( fstring search_in, fstring substring, bool use_case, bool search_from_end );
		fname conv_string_to_name( fstring in_string );
		fstring conv_name_to_string( fname in_name );
		fstring build_string_name( fstring append_to, fstring prefix, fname in_name, fstring suffix );
		fstring build_string_int( fstring append_to, fstring prefix, int in_int, fstring suffix );
		int32_t len( fstring s );
		fstring to_lower( fstring source_string );
		fstring build_string_double( fstring append_to, fstring prefix, double in_double, fstring suffix );
	};

	class u_kismet_math_library : public u_object {
	public:
		fvector get_forward_vector( frotator in_rot );
		frotator conv_vector_to_rotator( fvector in_vec );
		fvector conv_vector_2d_to_vector( fvector2d in_vector_2d, float z );
		frotator find_look_at_rotation( fvector start, fvector target );
		frotator r_interp_to( frotator current, frotator target, float delta_time, float interp_speed );
		double vector_distance( fvector v_1, fvector v_2 );
		flinear_color linear_color_lerp_using_hsv( flinear_color a, flinear_color b, float alpha );
		double sin( double a );
		double cos( double a );
		double acos( double a );
		double asin( double a );
		double atan2( double m_y, double m_x );
		double pow( double base, double exp );
		double abs( double a );
		double sqrt( double a );
		double atan( double a );
		double tan( double a );
	};
}
