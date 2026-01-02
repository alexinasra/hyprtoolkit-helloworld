#include <hyprutils/memory/SharedPtr.hpp>
#include <hyprutils/memory/UniquePtr.hpp>
#include <hyprutils/memory/Atomic.hpp>
#include <hyprutils/string/ConstVarList.hpp>
#include <hyprutils/string/String.hpp>
#include <hyprtoolkit/core/CoreMacros.hpp>
#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/window/Window.hpp>
#include <hyprtoolkit/element/Rectangle.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Text.hpp>
#include <hyprtoolkit/element/Button.hpp>


#define PROJECT_NAME "hyprtoolkit-helloworld"

using namespace Hyprutils::Memory;
using namespace Hyprutils::Math;
using namespace Hyprutils::String;
using namespace Hyprtoolkit;

#define SP CSharedPointer
#define WP CWeakPointer
#define UP CUniquePointer


static SP<IBackend> backend;

int main(int argc, char **argv) {
    setenv("HT_QUIET", "0", true); // Enable debug output.
    
    backend = IBackend::create();
    auto window = CWindowBuilder::begin()
        ->appTitle("Hyprtoolkit hello world")
        ->appClass("HelloWorldDemo")
        ->preferredSize({480, 180})
        ->commence();

    auto bgElement =CRectangleBuilder::begin()
            ->color( [] { return backend->getPalette()->m_colors.background; } )
            ->commence();
    window->m_rootElement->addChild(bgElement);

    auto layout = CColumnLayoutBuilder::begin()->commence();
    layout->setGrow(true);

    auto textElement = CTextBuilder::begin()
        ->text("Hello World!")
        ->commence();
    layout->addChild(textElement);

    auto buttonElement = CButtonBuilder::begin()
        ->label("Exit")
        ->onMainClick([w = WP<IWindow>{window}](auto) {
            if(w) w->close();
            backend->destroy();
        })
        ->commence();
    layout->addChild(buttonElement);
    window->m_rootElement->setGrow(true);
    window->m_rootElement->addChild(layout);
    
    window->m_events.closeRequest.listenStatic([w = WP<IWindow>{window}] {
        w->close();
        backend->destroy();
    });    
    window->open();
    backend->enterLoop();

    return 0;
}
