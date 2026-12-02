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
        virtual void BeginRender() = 0;
        virtual void EndRender() = 0;
        virtual void SetViewport() = 0;
        virtual void SetScissorRect() = 0;
        virtual void BindPipeline() = 0;
        virtual void BindVertexBuffer() = 0;
        virtual void BindIndexBuffer() = 0;

        virtual void Draw() = 0;
        virtual void DrawIndexed() = 0;

        // Synchronization
        virtual void TransitionResource() = 0;
        virtual void MemoryBarrier() = 0;

        // Transfer
        virtual void CopyBuffer() = 0;
        virtual void CopyBufferToTexture() = 0;
        virtual void CopyTextureToBuffer() = 0;
    };

} // namespace bloom::rhi

#endif // RHI_COMMAND_LIST_H