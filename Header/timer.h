#pragma once

class Timer {
public:
	f64 time_elapsed;
	f64 target_time;
	bool times_up;

	// Ctor
	Timer(f64 time_elapsed = 0.f, f64 target_time = 0.f)
		: time_elapsed{ time_elapsed },
		target_time{ target_time }, times_up{ false } {};

	~Timer() {};

	// if u want it to act like stopwatch
	// skip this func call if no wan stopwatch style
	void set(f64 duration_sec)
	{
		target_time = duration_sec;
	}

	// to be called every frame
	void update(f64 dt)
	{
		time_elapsed += dt;
	}

	void printTimer(s8 font)
	{
		char time[32];
		if(time_elapsed > 0)
		sprintf_s(time, "%.2f", time_elapsed);
		AEGfxPrint(font, time, -0.06f, 0.94f, 0.5f, 1.f, 1.f, 1.f, 1.f);
	}

	// to be called every frame
	// skip this func call if no wan stopwatch style
	void check()
	{
		if (time_elapsed >= target_time)
		{
			times_up = true;
			time_elapsed = 0.f;
			target_time = -1.f;
		}
	}

	void reset()
	{
		times_up = false;
	}
};
