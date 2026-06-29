 
 
 // -- Add this 
#include <tweeny-3.2.0.h>



			enum EFlags
			{
				FLAG_MOVABLE			= (1 <<  0),
				FLAG_LIMIT				= (1 <<  1),
				FLAG_SNAP				= (1 <<  2),
				FLAG_DRAGABLE			= (1 <<  3),
				FLAG_ATTACH				= (1 <<  4),
				FLAG_RESTRICT_X			= (1 <<  5),
				FLAG_RESTRICT_Y			= (1 <<  6),
				FLAG_NOT_CAPTURE		= (1 <<  7),
				FLAG_FLOAT				= (1 <<  8),
				FLAG_NOT_PICK			= (1 <<  9),
				FLAG_IGNORE_SIZE		= (1 << 10),
				FLAG_RTL				= (1 << 11),

				// -- Add this 
				FLAG_ANIMATED_BOARD 	= (1 << 12),
			};
			
			
			// -- Under this 
			long			GetWidth()		{ return m_lWidth; }
			long			GetHeight()		{ return m_lHeight; }
			
			// -- Add this 
			void			SetScale(float x, float y);
			void			SetAnimationType(std::string anim) { m_animationType = anim; }
			// -------
			


			// -- Under this 
			TWindowContainer	m_pChildList;
			bool				m_isUpdatingChildren;
			TWindowContainer	m_pReserveChildList;
			
			// -- Add this 
			D3DXVECTOR2			m_v2Scale;
			D3DXMATRIX			m_matScaling;
			std::optional<tweeny::tween<float>> m_sizeAnimation;
			
			enum class AnimationDirection { None, Showing, Hiding };
			AnimationDirection m_animDirection = AnimationDirection::None;
			std::string m_animationType = "def";
			// -------