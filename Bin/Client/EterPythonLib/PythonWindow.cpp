

// -- Add this 
#include "../EterLib/StateManager.h"
#include <directxmath/DirectXMath.h>

constexpr float fAnimationSpeed = 200.f; 
// you can replace constexpr with const if it didn't work for your compile
// also you can play with the speed if you want
// -------



	CWindow::CWindow(PyObject * ppyObject) :
		m_x(0),
		m_y(0),
		m_lWidth(0),
		m_lHeight(0),
		m_poHandler(ppyObject),
		m_bShow(false),
		m_pParent(nullptr),
		m_dwFlag(0),
		m_isUpdatingChildren(false)
	{
		[...]
		
		m_HorizontalAlign = HORIZONTAL_ALIGN_LEFT;
		m_VerticalAlign = VERTICAL_ALIGN_TOP;
		m_rect.bottom = m_rect.left = m_rect.right = m_rect.top = 0;
		m_limitBiasRect.bottom = m_limitBiasRect.left = m_limitBiasRect.right = m_limitBiasRect.top = 0;
		
		// -- Add this 
		D3DXMatrixIdentity(&m_matScaling);
	}
	
	
	
	// -- Replace this 
	void CWindow::Show()
	{
		
		
		if (IsFlag(FLAG_ANIMATED_BOARD))
		{
			if (!this->m_bShow || m_animDirection == AnimationDirection::Hiding)
			{
				this->m_bShow = true;
				m_animDirection = AnimationDirection::Showing;

				float currentScale = m_sizeAnimation.has_value() ? m_sizeAnimation.value().peek() : 0.0f;

				m_sizeAnimation = tweeny::from(currentScale)
					.to(1.0f)
					.during(static_cast<int>(fAnimationSpeed * (1.0f - currentScale)))
					.via(m_animationType)
					.onStep([this](tweeny::tween<float>& t, float scale) {
						SetScale(scale, scale);
						if (t.progress() == 1.0f)
						{
							SetScale(1.0f, 1.0f);
							m_animDirection = AnimationDirection::None;
							return true;
						}
						return false;
					});

				m_sizeAnimation.value().step(0.0f);
			}
			else
			{
				this->m_bShow = true;
				if (!m_sizeAnimation.has_value() || m_sizeAnimation.value().progress() == 1.0f)
					SetScale(1.0f, 1.0f);
			}
		}
		else
		{
			m_bShow = true;
		}
	}


	// -- Replace this 
	void CWindow::Hide()
	{
		if (IsFlag(FLAG_ANIMATED_BOARD))
		{
			if (m_bShow || m_animDirection == AnimationDirection::Showing)
			{
				m_animDirection = AnimationDirection::Hiding;

				float currentScale = m_sizeAnimation.has_value() ? m_sizeAnimation.value().peek() : 1.0f;

				m_sizeAnimation = tweeny::from(currentScale)
					.to(0.0f)
					.during(static_cast<int>(fAnimationSpeed * currentScale))
					.via(tweeny::InvertEasing(m_animationType))
					.onStep([this](tweeny::tween<float>& t, float scale) {
						SetScale(scale, scale);
						if (t.progress() == 1.0f)
						{
							SetScale(0.0f, 0.0f);
							m_bShow = false;
							m_animDirection = AnimationDirection::None;
							return true;
						}
						return false;
					});

				m_sizeAnimation.value().step(0.0f);
			}
			else
			{
				if (!m_sizeAnimation.has_value() || m_sizeAnimation.value().progress() == 1.0f)
				{
					m_bShow = false;
					SetScale(0.0f, 0.0f);
				}
			}
		}
		else
		{
			m_bShow = false;
		}
	}


	// -- Add this 
	void CWindow::SetScale(float fx, float fy)
	{
		m_v2Scale.x = fx;
		m_v2Scale.y = fy;
		UpdateRect();

		using namespace DirectX;

		XMFLOAT2 vCenter(m_x + (m_lWidth / 2), m_y + (m_lHeight / 2));
		XMStoreFloat4x4((XMFLOAT4X4*)&m_matScaling, XMMatrixTransformation2D(XMLoadFloat2((XMFLOAT2*)&vCenter), NULL, XMLoadFloat2((XMFLOAT2*)&m_v2Scale), XMLoadFloat2((XMFLOAT2*)&vCenter), NULL, XMVectorZero()));
	}
	// -------


	void CWindow::Update()
	{
		if (!IsShow())
			return;

		__RemoveReserveChildren();

		OnUpdate();

		// -- Add this 
		if (m_sizeAnimation)
			m_sizeAnimation.value().step(static_cast<uint32_t>(CTimer::instance().GetElapsedMilliecond()));
		// -------

		[...]
	}

	void CWindow::Render()
	{
		// -- Replace This XX
		if (!IsShow())
			return;
		
		// -- With This
		if (!IsRendering())
			return;

		OnRender();

		// -- Add this 
		D3DXMATRIX currentMat;
		STATEMANAGER.GetTransform(D3DTS_WORLD, &currentMat);

		D3DXMATRIX newMat;
		D3DXMatrixMultiply(&newMat, &currentMat, &m_matScaling);
		STATEMANAGER.SetTransform(D3DTS_WORLD, &newMat);
		// -------

		[...]
		[...]
		
		
		
		STATEMANAGER.SetTransform(D3DTS_WORLD, &currentMat); // -- Add this at the bottom
	}