namespace sdk {
	namespace math {
		constexpr double pi = 3.14159265358979323846;

		inline flinear_color from_rgb( float r, float g, float b, float a = 1.0f ) {
			return flinear_color{ r / 255.0f, g / 255.0f, b / 255.0f, a };
		}

		fmatrix get_rotation_matrix( const frotator& rotation ) {
			fmatrix matrix = {};

			const double pitch = rotation.m_pitch * pi / 180.0;
			const double yaw = rotation.m_yaw * pi / 180.0;
			const double roll = rotation.m_roll * pi / 180.0;

			const double sp = sin( pitch );
			const double cp = cos( pitch );
			const double sy = sin( yaw );
			const double cy = cos( yaw );
			const double sr = sin( roll );
			const double cr = cos( roll );

			matrix.m_x_plane.m_x = cp * cy;
			matrix.m_x_plane.m_y = cp * sy;
			matrix.m_x_plane.m_z = sp;

			matrix.m_y_plane.m_x = sr * sp * cy - cr * sy;
			matrix.m_y_plane.m_y = sr * sp * sy + cr * cy;
			matrix.m_y_plane.m_z = -sr * cp;

			matrix.m_z_plane.m_x = -( cr * sp * cy + sr * sy );
			matrix.m_z_plane.m_y = cy * sr - cr * sp * sy;
			matrix.m_z_plane.m_z = cr * cp;

			matrix.m_w_plane.m_w = 1.0;

			return matrix;
		}

		bool world_to_screen( fvector world_location, fvector2d* screen_position, u_canvas* canvas ) {
			auto matrix = get_rotation_matrix( g_camera_rotation );

			fvector x_axis = { matrix.m_x_plane.m_x, matrix.m_x_plane.m_y, matrix.m_x_plane.m_z };
			fvector y_axis = { matrix.m_y_plane.m_x, matrix.m_y_plane.m_y, matrix.m_y_plane.m_z };
			fvector z_axis = { matrix.m_z_plane.m_x, matrix.m_z_plane.m_y, matrix.m_z_plane.m_z };

			auto delta = world_location - g_camera_location;

			fvector transform = {
				delta.dot( y_axis ),
				delta.dot( z_axis ),
				delta.dot( x_axis )
			};

			if ( transform.m_z < 0.01 )
				return false;

			auto width_center = canvas->clip_x() / 2;
			auto height_center = canvas->clip_y() / 2;

			double fov_multiplier = width_center / tan( g_field_of_view * pi / 360.0 );
			screen_position->m_x = width_center + transform.m_x * fov_multiplier / transform.m_z;
			screen_position->m_y = height_center - transform.m_y * fov_multiplier / transform.m_z;
			return true;
		}

		bool in_screen( fvector2d position, u_canvas* canvas ) {
			return position.m_x >= 0 && position.m_x <= canvas->clip_x() &&
				   position.m_y >= 0 && position.m_y <= canvas->clip_y();
		}

		flinear_color get_rarity_color( e_fort_rarity rarity ) {
			switch ( rarity ) {
				case e_fort_rarity::common:       return flinear_color{ 0.73f, 0.73f, 0.73f, 1.0f };
				case e_fort_rarity::uncommon:     return flinear_color{ 0.38f, 0.67f, 0.23f, 1.0f };
				case e_fort_rarity::rare:         return flinear_color{ 0.29f, 0.50f, 1.0f, 1.0f };
				case e_fort_rarity::epic:         return flinear_color{ 0.82f, 0.43f, 0.96f, 1.0f };
				case e_fort_rarity::legendary:    return flinear_color{ 1.0f, 0.74f, 0.24f, 1.0f };
				case e_fort_rarity::mythic:       return flinear_color{ 1.0f, 0.84f, 0.0f, 1.0f };
				case e_fort_rarity::transcendent: return flinear_color{ 0.0f, 0.80f, 0.98f, 1.0f };
				default:                          return flinear_color{ 0.73f, 0.73f, 0.73f, 1.0f };
			}
		}
	}
}