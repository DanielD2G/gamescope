#pragma once

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <linux/sync_file.h>
#include <memory>
#include <sys/ioctl.h>
#include <unistd.h>
#include <utility>

namespace droiddeck
{
    inline bool ProducerAcquireEnabled()
    {
        static const bool enabled = [] {
            const char *value = std::getenv("GAMESCOPE_DROIDDECK_PRODUCER_ACQUIRE");
            return value && std::strcmp(value, "1") == 0;
        }();
        return enabled;
    }

    // Status 1 is success, 0 is pending, everything else is unsafe.
    inline int ProducerFenceStatus(int fd)
    {
        sync_file_info info{};
        if (fd < 0 || ioctl(fd, SYNC_IOC_FILE_INFO, &info) < 0 || !info.num_fences)
            return -1;
        return info.status;
    }

    class ProducerFence
    {
    public:
        explicit ProducerFence(int fd) : m_fd(fd) {}
        ProducerFence(ProducerFence &&other) noexcept : m_fd(other.TakeFd()) {}
        ProducerFence(const ProducerFence &) = delete;
        ProducerFence &operator=(const ProducerFence &) = delete;
        ~ProducerFence() { if (m_fd >= 0) close(m_fd); }

        int SyncStatus() const { return ProducerFenceStatus(m_fd); }
        int Dup() const { return m_fd < 0 ? -1 : fcntl(m_fd, F_DUPFD_CLOEXEC, 0); }
        int SignaledFd() const { return SyncStatus() == 1 ? m_fd : -1; }
        int Fd() const { return m_fd; }
        int TakeFd() { return std::exchange(m_fd, -1); }

    private:
        int m_fd;
    };

    // This slot belongs to one nested surface and is cleared by *every*
    // attach request, even if the client reuses the same wl_buffer object.
    struct PendingProducerFence
    {
        std::shared_ptr<ProducerFence> fence;
        uint32_t sequence = 0;
        const void *buffer = nullptr;

        std::shared_ptr<ProducerFence> Consume(bool attached, uint32_t seq, const void *current)
        {
            auto owned = std::exchange(fence, {});
            const bool same = attached && seq == sequence && current && current == buffer;
            return same ? owned : nullptr;
        }
    };
}
