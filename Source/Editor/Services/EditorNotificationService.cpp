#include "EditorNotificationService.h"

#include <algorithm>
#include <utility>

namespace SSB::Editor
{
    void EditorNotificationService::Push(
        std::string message,
        NotificationType type,
        float duration)
    {
        if (message.empty())
            return;

        m_Notifications.push_back({
            std::move(message),
            type,

            std::max(duration, 0.0f)
            });
    }

    void EditorNotificationService::Update(float deltaTime)
    {
        deltaTime = std::max(deltaTime, 0.0f);

        for (auto& notification : m_Notifications)
            notification.Duration -= deltaTime;

        std::erase_if(
            m_Notifications,
            [](const EditorNotification& notification)
            {
                return notification.Duration <= 0.0f;

            }
        );
    }

    const std::vector<EditorNotification>&
        EditorNotificationService::GetNotifications() const noexcept
    {
        return m_Notifications;
    }

    void EditorNotificationService::Clear() noexcept
    {
        m_Notifications.clear();
    }
}



