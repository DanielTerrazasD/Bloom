#ifndef RHI_COMMAND_LIST_H
#define RHI_COMMAND_LIST_H

namespace bloom::rhi
{
    struct ICommandList
    {
    public:
        ICommandList() = default;
        virtual ~ICommandList() = default;

        // Rendering

        // Synchronization

        // Transfer
    };

} // namespace bloom::rhi

#endif // RHI_COMMAND_LIST_H