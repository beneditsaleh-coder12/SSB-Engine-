#include "AssetDragDrop.h"

#include <SSB/UI/Immediate.h>

namespace SSB::Editor
{
    bool AssetDragDrop::BeginDrag(
        const std::filesystem::path& assetPath)
    {
        const std::string path = assetPath.string();

        if (path.empty())
            return false;

        if (SSB::UI::Immediate::BeginDragDropSource())

        {
            SSB::UI::Immediate::SetDragDropPayload(
                PayloadType.data(),
                path.c_str(),
                path.size() + 1);

            SSB::UI::Immediate::TextUnformatted(
                assetPath.filename().string().c_str());

            SSB::UI::Immediate::EndDragDropSource();
            return true;
        }

        return false;
    }

    bool AssetDragDrop::AcceptDrop(
        std::filesystem::path& outputPath)
    {
        if (!SSB::UI::Immediate::BeginDragDropTarget())

            return false;

        const SSB::UI::Immediate::Payload* payload =
            SSB::UI::Immediate::AcceptDragDropPayload(PayloadType.data());

        if (!payload)
        {
            SSB::UI::Immediate::EndDragDropTarget();
            return false;
        }

        const char* path =
            static_cast<const char*>(payload->Data);

        outputPath = std::filesystem::path(path);

        SSB::UI::Immediate::EndDragDropTarget();

        return true;
    }
}
