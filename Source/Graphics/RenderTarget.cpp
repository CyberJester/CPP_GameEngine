#include "RenderTarget.h"

// Constructor
RenderTarget::RenderTarget()
{

}
// Destructor
RenderTarget::~RenderTarget()
{
    Shutdown();
};

bool RenderTarget::Initialize(
    ID2D1Factory* factory,
    HWND hwnd) 
{
    CoCreateGuid(&m_id);

    if (factory == nullptr || hwnd == nullptr)
        return false;

    m_factory = factory;

    RECT rc = {};
    if (!GetClientRect(hwnd, &rc))
        return false;

    m_width = rc.right - rc.left;
    m_height = rc.bottom - rc.top;

    D2D1_SIZE_U size = D2D1::SizeU(
        m_width,
        m_height);

    HRESULT hr = m_factory->CreateHwndRenderTarget(
        D2D1::RenderTargetProperties(),
        D2D1::HwndRenderTargetProperties(hwnd, size),
        &m_renderTarget);

    return SUCCEEDED(hr);
}

void RenderTarget::BeginDraw()
{
    if (m_renderTarget)
        m_renderTarget->BeginDraw();
}

HRESULT RenderTarget::EndDraw()
{
    if (!m_renderTarget)
        return E_POINTER;

    return m_renderTarget->EndDraw();
}

void RenderTarget::Clear(Color color)
{
    if (!m_renderTarget)
        return;

    m_renderTarget->Clear(
        D2D1::ColorF(
            color.R / 255.0f,
            color.G / 255.0f,
            color.B / 255.0f,
            color.A / 255.0f));
}

void RenderTarget::SetVisible(bool visible)
{
    m_IsVisible = visible;
}

bool RenderTarget::IsVisible() const
{
    return m_IsVisible;
}
void RenderTarget::Shutdown()
{
    if (m_renderTarget)
    {
        m_renderTarget->Release();
        m_renderTarget = nullptr;
    }

    m_factory = nullptr;
}

GUID RenderTarget::GetID()
{
    return m_id;
}
