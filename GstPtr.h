#pragma once

#include <memory>

#include <gst/gst.h>


struct GstUnref
{
    void operator() (GstObject* object)
        { gst_object_unref(object); }

    void operator() (GstBus* bus)
        { (*this)(GST_OBJECT(bus)); }

    void operator() (GstMessage* message)
        { gst_message_unref(message); }

    void operator() (GstCaps* caps)
        { gst_caps_unref(caps); }

    void operator() (GstClock* clock)
        { (*this)(GST_OBJECT(clock)); }

    void operator() (GstElement* element)
        { (*this)(GST_OBJECT(element)); }

    void operator() (GstPad* pad)
        { (*this)(GST_OBJECT(pad)); }

    void operator() (GstSample* sample)
        { gst_sample_unref(sample); }

    void operator() (GstBuffer* buffer)
        { gst_buffer_unref(buffer); }

    void operator() (GstDevice* device)
        { (*this)(GST_OBJECT(device)); }

    void operator() (GstStructure* structure)
        { gst_structure_free(structure); }

    void operator() (GstElementFactory* factory)
        { (*this)(GST_OBJECT(factory)); }
};

typedef
    std::unique_ptr<
        GstObject,
        GstUnref> GstObjectPtr;
typedef
    std::unique_ptr<
        GstBus,
        GstUnref> GstBusPtr;
typedef
    std::unique_ptr<
        GstMessage,
        GstUnref> GstMessagePtr;
typedef
    std::unique_ptr<
        GstCaps,
        GstUnref> GstCapsPtr;
typedef
    std::unique_ptr<
        GstClock,
        GstUnref> GstClockPtr;
typedef
    std::unique_ptr<
        GstElement,
        GstUnref> GstElementPtr;
typedef
    std::unique_ptr<
        GstPad,
        GstUnref> GstPadPtr;
typedef
    std::unique_ptr<
        GstSample,
        GstUnref> GstSamplePtr;
typedef
    std::unique_ptr<
        GstBuffer,
        GstUnref> GstBufferPtr;
typedef
    std::unique_ptr<
        GstDevice,
        GstUnref> GstDevicePtr;
typedef
    std::unique_ptr<
        GstStructure,
        GstUnref> GstStructurePtr;
typedef
    std::unique_ptr<
        GstElementFactory,
        GstUnref> GstElementFactoryPtr;

// protects from floating references
template<class GstType>
std::unique_ptr<GstType, GstUnref>
MakeGstPtr(GstType* gstObject)
{
    if(!gstObject)
        return nullptr;

    if(GST_IS_OBJECT(gstObject) && g_object_is_floating(GST_OBJECT(gstObject)))
        gst_object_ref_sink(gstObject); // resets floating reference flag

    return std::unique_ptr<GstType, GstUnref>(gstObject);
}
