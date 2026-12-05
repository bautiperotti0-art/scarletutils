#ifdef GEODE_IS_ANDROID
#include "../includes.hpp"
#include <Geode/modify/CCEGLViewProtocol.hpp>
#include <imgui.h>

using namespace geode::prelude;

static void updateImGuiTouchPos(float x, float y) {
    auto glView = CCEGLView::sharedOpenGLView();
    auto frameSize = glView->getFrameSize();
    auto& io = ImGui::GetIO();

    // Permite arrastrar la ventana únicamente desde la barra de título "Scarlet Utils"
    io.ConfigWindowsMoveFromTitleBarOnly = true;

    if (frameSize.width > 0 && frameSize.height > 0 && io.DisplaySize.x > 0 && io.DisplaySize.y > 0) {
        float scaleX = io.DisplaySize.x / frameSize.width;
        float scaleY = io.DisplaySize.y / frameSize.height;
        io.AddMousePosEvent(x * scaleX, y * scaleY);
    } else {
        io.AddMousePosEvent(x, y);
    }
}

class $modify(ScarletNativeTouchFix, CCEGLViewProtocol) {
    void handleTouchesBegin(int num, int ids[], float xs[], float ys[], double timestamp) {
        if (menuVisible && num > 0) {
            auto& io = ImGui::GetIO();
            updateImGuiTouchPos(xs[0], ys[0]);
            io.MousePos = io.MousePosPrev; // Fuerza detección inmediata en el título
            updateImGuiTouchPos(xs[0], ys[0]);
            io.AddMouseButtonEvent(0, true);
            if (io.WantCaptureMouse) return;
        }
        CCEGLViewProtocol::handleTouchesBegin(num, ids, xs, ys, timestamp);
    }

    void handleTouchesMove(int num, int ids[], float xs[], float ys[], double timestamp) {
        if (menuVisible && num > 0) {
            auto& io = ImGui::GetIO();
            updateImGuiTouchPos(xs[0], ys[0]);
            io.AddMouseButtonEvent(0, true);
            if (io.WantCaptureMouse) return;
        }
        CCEGLViewProtocol::handleTouchesMove(num, ids, xs, ys, timestamp);
    }

    void handleTouchesEnd(int num, int ids[], float xs[], float ys[], double timestamp) {
        if (menuVisible && num > 0) {
            auto& io = ImGui::GetIO();
            updateImGuiTouchPos(xs[0], ys[0]);
            io.AddMouseButtonEvent(0, false);
            if (io.WantCaptureMouse) return;
        }
        CCEGLViewProtocol::handleTouchesEnd(num, ids, xs, ys, timestamp);
    }
};
#endif
