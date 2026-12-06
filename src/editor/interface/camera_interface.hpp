#pragma once
#include <imgui.h>
#include <iostream>
#include <memory>
#include <tinyfiledialogs.h>

#include "i_interface.hpp"
#include "editor/workspace/workspaces.hpp"
#include "util/screenshot.hpp"

class CameraInterface : public IInterface {
public:
    CameraInterface() { }

    virtual void Draw() override {
        auto cam = Camera::activeCamera;
        if (!cam) return;
        ImGui::SeparatorText("Scene Camera");

        auto pos = cam->position;
        ImGui::DragFloat3("Camera Position", &pos.x, 0.01f);
        cam->SetPosition(pos);

        auto rot = cam->rotation;
        ImGui::DragFloat3("Camera Rotation", &rot.x, 0.01f);
        cam->SetRotation(rot);

        auto fov = cam->fieldOfView;
        ImGui::DragFloat("Camera FoV", &fov, 0.01f);
        cam->SetFieldOfView(fov);
    }

    virtual ~CameraInterface() override = default;
};
