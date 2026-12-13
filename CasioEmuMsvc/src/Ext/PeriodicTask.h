#pragma once
#include <SDL.h>
#include <functional>
#ifndef __EMSCRIPTEN__
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <thread>
#endif

namespace casioemu {
	// A repeating timer whose Stop() returns only after the callback has finished.
	// (SDL_RemoveTimer does not wait, which left callbacks running on freed objects.)
	class PeriodicTask {
		std::function<void()> task;
#ifdef __EMSCRIPTEN__
		SDL_TimerID id = 0;
		static Uint32 Run(Uint32 interval, void* self) {
			static_cast<PeriodicTask*>(self)->task();
			return interval;
		}
#else
		std::thread worker;
		std::mutex mutex;
		std::condition_variable cv;
		bool stopping = false;
#endif
	public:
		PeriodicTask() = default;
		PeriodicTask(const PeriodicTask&) = delete;
		PeriodicTask& operator=(const PeriodicTask&) = delete;
		~PeriodicTask() { Stop(); }

		void Start(Uint32 interval_ms, std::function<void()> callback) {
			Stop();
			task = std::move(callback);
#ifdef __EMSCRIPTEN__
			id = SDL_AddTimer(interval_ms, Run, this);
#else
			stopping = false;
			worker = std::thread([this, interval_ms] {
				std::unique_lock lock(mutex);
				while (!cv.wait_for(lock, std::chrono::milliseconds(interval_ms), [this] { return stopping; })) {
					lock.unlock();
					task();
					lock.lock();
				}
			});
#endif
		}

		void Stop() {
#ifdef __EMSCRIPTEN__
			if (id) SDL_RemoveTimer(id);
			id = 0;
#else
			{
				const std::lock_guard lock(mutex);
				stopping = true;
			}
			cv.notify_all();
			if (worker.joinable()) worker.join();
#endif
		}
	};
}
