#include "Renderer.h"

// Constructor
Renderer::Renderer()
{}

// Destructor
Renderer::~Renderer()
{
    Shutdown();
}

// Initialize Direct2D
bool Renderer::Initialize()
{
    HRESULT hr = D2D1CreateFactory(
        D2D1_FACTORY_TYPE_SINGLE_THREADED,
        &m_factory);

    if (FAILED(hr))
        return false;

    return true;
}

GUID Renderer::CreateRenderTarget(HWND hwnd)
{
    // Create a new RenderTarget.
    auto target = std::make_unique<RenderTarget>();

    // Initialize it using our shared Direct2D factory.
    if (!target->Initialize(m_factory, hwnd))
        return GUID{};

    // Save its identifier.
    GUID targetID = target->GetID();

    // Add it to our collection.
    m_renderTargets.push_back(std::move(target));

    return targetID;
}

void Renderer::Clear(Color color)
{
    if (m_activeRenderTarget)
        m_activeRenderTarget->Clear(color);
};

// Begin drawing
void Renderer::BeginDraw()
{
    m_activeRenderTarget->BeginDraw();
}

// End drawing
void Renderer::EndDraw()
{
    m_activeRenderTarget->EndDraw();
}

// Get a RenderTarget by it's ID.
RenderTarget* Renderer::GetRenderTarget(GUID id)
{
    for (const auto& target : m_renderTargets)
    {
        if (InlineIsEqualGUID(target->GetID(), id))
        {
            return target.get();
        }
    }

    return nullptr;
}

bool Renderer::SetActiveRenderTarget(GUID id)
{
    RenderTarget* target = GetRenderTarget(id);

    if (target == nullptr)
        return false;

    m_activeRenderTarget = target;

    return true;
}
// Shutdown
void Renderer::Shutdown()
{
    m_activeRenderTarget = nullptr;

    m_renderTargets.clear();

    if (m_factory)
    {
        m_factory->Release();
        m_factory = nullptr;
    }
}