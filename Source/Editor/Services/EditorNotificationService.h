#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace SSB::Editor
{
    enum class NotificationType : std::uint8_t
    {
        Info,
        Success,
        Warning,

        Error
    };

    struct EditorNotification
    {
        std::string Message;
        NotificationType Type = NotificationType::Info;
        float Duration = 3.0f;
    };

    class EditorNotificationService
    {
    public:
        void Push(
            std::string message,
            NotificationType type = NotificationType::Info,
            float duration = 3.0f
        );

        void Update(float deltaTime);

        [[nodiscard]]
        const std::vector<EditorNotification>& GetNotifications() const noexcept;

        void Clear() noexcept;

    private:
        std::vector<EditorNotification> m_Notifications;
    };
}
