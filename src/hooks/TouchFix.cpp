#include "../includes.hpp"
#include <Geode/modify/CCTouchDispatcher.hpp>
#include <imgui.h>

using namespace geode::prelude;

class $modify(ScarletTouchFix, CCTouchDispatcher) {
    void touches(CCSet* touches, CCEvent* event, unsigned int index) {
        if (menuVisible && touches && touches->count() > 0) {
            auto* touch = static_cast<CCTouch*>(touches->anyObject());
            if (touch) {
                auto pos = touch->getLocationInView();
                auto glView = CCEGLView::sharedOpenGLView();
                auto frameSize = glView->getFrameSize();
                auto& io = ImGui::GetIO();

                if (frameSize.width > 0 && frameSize.height > 0 && io.DisplaySize.x > 0 && io.DisplaySize.y > 0) {
                    float scaleX = io.DisplaySize.x / frameSize.width;
                    float scaleY = io.DisplaySize.y / frameSize.height;
                    io.AddMousePosEvent(pos.x * scaleX, pos.y * scaleY);
                } else {
                    io.AddMousePosEvent(pos.x, pos.y);
                }

                // index 0 = Began (dedo apoya), index 1 = Moved, index 2 = Ended, index 3 = Cancelled
                if (index == 0) {
                    io.AddMouseButtonEvent(0, true);
                } else if (index == 2 || index == 3) {
                    io.AddMouseButtonEvent(0, false);
                }

                // Si tocás adentro de la ventana del menú, bloquea que el toque pase al juego de atrás
                if (io.WantCaptureMouse) {
                    return;
                }
            }
        }

        CCTouchDispatcher::touches(touches, event, index);
    }
};
