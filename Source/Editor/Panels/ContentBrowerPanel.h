#pragma once

#include "EditorPanel.h"

#include <filesystem>
#include <mutex>
#include <memory>
#include <string>

namespace SSB::Editor
{
    class ContentBrowserPanel final : public EditorPanel
    {
    public:
        ContentBrowserPanel() = default;

        void OnSSBUIRender(EditorContext& context) override;

        [[nodiscard]]
        std::string_view GetName() const

            noexcept override
        {
            return "Content Browser";
        }

    private:
        struct DialogResult { std::mutex Mutex; std::string Path; };
        static void DialogSelected(void* userdata, const char* const* files, int filter);
        std::shared_ptr<DialogResult> m_ImportResult = std::make_shared<DialogResult>();
        std::shared_ptr<DialogResult> m_TextureImportResult = std::make_shared<DialogResult>();
        std::shared_ptr<DialogResult> m_ExportResult = std::make_shared<DialogResult>();
        std::string m_ExportSource;
        std::filesystem::path m_CurrentDirectory;
        std::filesystem::path m_CurrentProjectRoot;
    };
}
