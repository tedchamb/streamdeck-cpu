//==============================================================================
/**
@file       MyStreamDeckPlugin.cpp

@brief      CPU plugin

@copyright  (c) 2018, Corsair Memory, Inc.
			This source code is licensed under the MIT-style license found in the LICENSE file.

**/
//==============================================================================

#include "MyStreamDeckPlugin.h"
#include <atomic>
#include <cairo.h>

#ifdef __APPLE__
	#include "macOS/CpuUsageHelper.h"
#else
	#include "Windows/CpuUsageHelper.h"
#endif

#include <StreamDeckSDK/ESDConnectionManager.h>

class CallBackTimer
{
public:
    CallBackTimer() :_execute(false) { }

    ~CallBackTimer()
    {
        if( _execute.load(std::memory_order_acquire) )
        {
            stop();
        };
    }

    void stop()
    {
        _execute.store(false, std::memory_order_release);
        if(_thd.joinable())
            _thd.join();
    }

    void start(int interval, std::function<void(void)> func)
    {
        if(_execute.load(std::memory_order_acquire))
        {
            stop();
        };
        _execute.store(true, std::memory_order_release);
        _thd = std::thread([this, interval, func]()
        {
            while (_execute.load(std::memory_order_acquire))
            {
                func();
                std::this_thread::sleep_for(std::chrono::milliseconds(interval));
            }
        });
    }

    bool is_running() const noexcept
    {
        return (_execute.load(std::memory_order_acquire) && _thd.joinable());
    }

private:
    std::atomic<bool> _execute;
    std::thread _thd;
};

MyStreamDeckPlugin::MyStreamDeckPlugin()
{
	mCpuUsageHelper = new CpuUsageHelper();
	mTimer = new CallBackTimer();
	mTimer->start(1000, [this]()
	{
		this->UpdateTimer();
	});
}

MyStreamDeckPlugin::~MyStreamDeckPlugin()
{
	if(mTimer != nullptr)
	{
		mTimer->stop();
		
		delete mTimer;
		mTimer = nullptr;
	}
	
	if(mCpuUsageHelper != nullptr)
	{
		delete mCpuUsageHelper;
		mCpuUsageHelper = nullptr;
	}
}

void MyStreamDeckPlugin::UpdateTimer()
{
	//
	// Warning: UpdateTimer() is running in the timer thread
	//
	if(mConnectionManager != nullptr)
	{
		mVisibleContextsMutex.lock();
		int currentValue = mCpuUsageHelper->GetCurrentCPUValue();
		for (const std::string& context : mVisibleContexts)
		{
			mConnectionManager->SetTitle(std::to_string(currentValue) + "!", context, kESDSDKTarget_HardwareAndSoftware);
			updateImage(mConnectionManager, context);
		}
		mVisibleContextsMutex.unlock();
	}
}

void MyStreamDeckPlugin::KeyDownForAction(const std::string& inAction, const std::string& inContext, const json &inPayload, const std::string& inDeviceID)
{
	// Nothing to do
}

void MyStreamDeckPlugin::KeyUpForAction(const std::string& inAction, const std::string& inContext, const json &inPayload, const std::string& inDeviceID)
{
	// Nothing to do
}

void MyStreamDeckPlugin::WillAppearForAction(const std::string& inAction, const std::string& inContext, const json &inPayload, const std::string& inDeviceID)
{
	// Remember the context
	mVisibleContextsMutex.lock();
	mVisibleContexts.insert(inContext);
	mVisibleContextsMutex.unlock();
}

void MyStreamDeckPlugin::WillDisappearForAction(const std::string& inAction, const std::string& inContext, const json &inPayload, const std::string& inDeviceID)
{
	// Remove the context
	mVisibleContextsMutex.lock();
	mVisibleContexts.erase(inContext);
	mVisibleContextsMutex.unlock();
}

void MyStreamDeckPlugin::DeviceDidConnect(const std::string& inDeviceID, const json &inDeviceInfo)
{
	// Nothing to do
}

void MyStreamDeckPlugin::DeviceDidDisconnect(const std::string& inDeviceID)
{
	// Nothing to do
}

void MyStreamDeckPlugin::SendToPlugin(const std::string& inAction, const std::string& inContext, const json &inPayload, const std::string& inDeviceID)
{
	// Nothing to do
}

void MyStreamDeckPlugin::updateImage(ESDConnectionManager* mConnectionManager, const std::string& context) {
	/*
    // Get the current date
    time_t now = time(0);
    tm *ltm = localtime(&now);
    int monthIndex = ltm->tm_mon; // tm_mon is 0-based
    int day = ltm->tm_mday;

    const char* monthNames[] = {"JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};
    std::string month = monthNames[monthIndex];

    std::cout << "Updating image. currentDate: " << asctime(ltm) << " month: " << month << " day: " << day << std::endl;

    // Create a canvas element to draw the date
    int width = 144, height = 144;
    cairo_surface_t *surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, width, height);
    cairo_t *ctx = cairo_create(surface);

    // Draw a background color
    cairo_set_source_rgb(ctx, 0.0, 0.0, 0.0); // Assuming black background
    cairo_rectangle(ctx, 0, 0, width, height);
    cairo_fill(ctx);

    // Draw month at the top with a smaller font
    cairo_set_source_rgb(ctx, 1.0, 1.0, 1.0); // Assuming white color for month text
    cairo_select_font_face(ctx, "Arial", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(ctx, 30);
    cairo_move_to(ctx, width / 2 - 30, 30);
    cairo_show_text(ctx, month.c_str());

    // Draw day at the bottom with a larger font
    cairo_set_source_rgb(ctx, 1.0, 1.0, 1.0); // Assuming white color for day text
    cairo_set_font_size(ctx, 80);
    cairo_move_to(ctx, width / 2 - 20, height - 30);
    cairo_show_text(ctx, std::to_string(day).c_str());

    // Convert to PNG and encode to base64
    std::ostringstream imageData;
    cairo_surface_write_to_png_stream(surface, [](void* closure, const unsigned char* data, unsigned int length) -> cairo_status_t {
        std::ostringstream* ss = static_cast<std::ostringstream*>(closure);
        ss->write(reinterpret_cast<const char*>(data), length);
        return CAIRO_STATUS_SUCCESS;
    }, &imageData);

    std::string imageBase64 = imageData.str(); // This is your base64-encoded PNG data

    // Clean up
    cairo_destroy(ctx);
    cairo_surface_destroy(surface);
*/

	// Create a canvas element with a white background
    int width = 144, height = 144;
    cairo_surface_t *surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, width, height);
    if (!surface) {
        std::cerr << "Failed to create Cairo surface!" << std::endl;
        return;
    }

    cairo_t *ctx = cairo_create(surface);
    if (!ctx) {
        std::cerr << "Failed to create Cairo context!" << std::endl;
        cairo_surface_destroy(surface);
        return;
    }

    // Set the background to white
    cairo_set_source_rgb(ctx, 1.0, 1.0, 1.0);  // RGB for white
    cairo_paint(ctx);  // Fill the surface with white color

    // Convert the surface to PNG and encode to base64
    std::ostringstream imageData;
    cairo_surface_write_to_png_stream(surface, [](void* closure, const unsigned char* data, unsigned int length) -> cairo_status_t {
        std::ostringstream* ss = static_cast<std::ostringstream*>(closure);
        ss->write(reinterpret_cast<const char*>(data), length);
        return CAIRO_STATUS_SUCCESS;
    }, &imageData);

    std::string imageBase64 = imageData.str();

	std::string imageBase642 = "iVBORw0KGgoAAAANSUhEUgAAAAUAAAAFCAYAAACNbyblAAAAHElEQVQI12P4//8/w38GIAXDIBKE0DHxgljNBAAO9TXL0Y4OHwAAAABJRU5ErkJggg==";

    // Set the image using the connection manager
    mConnectionManager->SetImage(imageBase64, context, kESDSDKTarget_HardwareAndSoftware);
}
