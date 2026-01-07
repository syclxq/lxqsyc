#include <napi/native_api.h>
#include <cmath>
#include <vector>
#include <mutex>
#include <thread>
#include <atomic>
#include <chrono>

static std::vector<float> g_buffer;
static std::mutex g_mutex;
static std::atomic<bool> g_running(false);
static std::thread g_worker;
static float g_phase = 0.0f;

static napi_value StartSignal(napi_env env, napi_callback_info info)
{
    if (g_running.exchange(true)) {
        napi_value ret;
        napi_get_undefined(env, &ret);
        return ret;
    }

    g_worker = std::thread([]() {
        const float freq = 1.0f;
        const float amp = 1.0f;
        const float sampleRate = 200.0f;
        const float dt = 1.0f / sampleRate;

        while (g_running.load()) {
            float v = amp * std::sin(2.0f * 3.1415926f * freq * g_phase);

            {
                std::lock_guard<std::mutex> lk(g_mutex);
                g_buffer.push_back(v);
                if (g_buffer.size() > 4000) {
                    g_buffer.erase(g_buffer.begin(), g_buffer.begin() + 2000);
                }
            }

            g_phase += dt;
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
    });

    napi_value ret;
    napi_get_undefined(env, &ret);
    return ret;
}

static napi_value StopSignal(napi_env env, napi_callback_info info)
{
    if (!g_running.exchange(false)) {
        napi_value ret;
        napi_get_undefined(env, &ret);
        return ret;
    }

    if (g_worker.joinable()) {
        g_worker.join();
    }

    napi_value ret;
    napi_get_undefined(env, &ret);
    return ret;
}

static napi_value ReadChunk(napi_env env, napi_callback_info info)
{
    std::vector<float> out;
    {
        std::lock_guard<std::mutex> lk(g_mutex);
        const size_t n = g_buffer.size();
        const size_t take = (n > 64) ? 64 : n;
        out.insert(out.end(), g_buffer.begin(), g_buffer.begin() + take);
        g_buffer.erase(g_buffer.begin(), g_buffer.begin() + take);
    }

    napi_value arr;
    napi_create_array_with_length(env, out.size(), &arr);

    for (size_t i = 0; i < out.size(); ++i) {
        napi_value num;
        napi_create_double(env, static_cast<double>(out[i]), &num);
        napi_set_element(env, arr, i, num);
    }

    return arr;
}

static napi_value Init(napi_env env, napi_value exports)
{
    napi_property_descriptor desc[] = {
        { "startSignal", 0, StartSignal, 0, 0, 0, napi_default, 0 },
        { "stopSignal",  0, StopSignal,  0, 0, 0, napi_default, 0 },
        { "readChunk",   0, ReadChunk,   0, 0, 0, napi_default, 0 },
    };
    napi_define_properties(env, exports, sizeof(desc) / sizeof(desc[0]), desc);
    return exports;
}

NAPI_MODULE(entry, Init);
