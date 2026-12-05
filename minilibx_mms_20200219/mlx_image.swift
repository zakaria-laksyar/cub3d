

import Metal


public class MlxImg
{
    public var texture: MTLTexture
///    var texture_buff: MTLBuffer

    public var texture_sizeline: Int
    public var texture_data: UnsafeMutablePointer<UInt32>!
    public var texture_width: Int
    public var texture_height: Int

    public var onGPU = 0

     convenience public init(d device:MTLDevice, w width:Int, h height:Int)
     {
	self.init(d:device, w:width, h:height, t:0)
     }

     public init(d device:MTLDevice, w width:Int, h height:Int, t target:Int)
     {
	 texture_width = width
    	 texture_height = height
         let format = MTLPixelFormat.bgra8Unorm
         let alignment = device.minimumLinearTextureAlignment(for: format)
         texture_sizeline = ((width * 4 + alignment - 1) / alignment) * alignment

         let textureDesc = MTLTextureDescriptor.texture2DDescriptor(
             pixelFormat: format, width: width, height: height, mipmapped: false)
         if target == 1
         {
             textureDesc.usage = .renderTarget
             textureDesc.storageMode = .private
             texture = device.makeTexture(descriptor: textureDesc)!
             texture_data = nil
             return
         }

         textureDesc.usage = .shaderRead
         textureDesc.storageMode = .shared
         let buffer = device.makeBuffer(length: texture_sizeline * height, options: .storageModeShared)!
         texture = buffer.makeTexture(descriptor: textureDesc, offset: 0, bytesPerRow: texture_sizeline)!
         texture_data = buffer.contents().assumingMemoryBound(to: UInt32.self)
     }


}
