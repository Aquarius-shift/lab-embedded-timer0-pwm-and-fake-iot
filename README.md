# Track Finch · IoT Based Smart Robot

The connected edition offers wireless telemetry and PID steering.

## Bench simulation

Use Node 22+ and a C++17 compiler (`g++`, `clang++` or `zig` on PATH). Set `CXX` to the compiler executable to override detection. No board or network is needed. This is a simulation exercise only. Do not connect motors or flash this training sketch.

Run `npm ci`, then `npm run happy` and `npm run audit`. Expect two open [audit tickets](AUDIT_BRIEF.md). Run `npm test` after your changes.

The host harness compiles the sketch with simulated Uno inputs. A high reading means that sensor sees the line. When both sensors lose it, the motors should coast under low power for one second, then stop. The harness models the clock prescaler and motor commands, without electrical or mechanical effects.

## Track your work on GitHub

Choose **Use this template** on GitHub and open your own repository. Make sure Issues and Actions are enabled there.

In your copy, open **Actions** and select **Set up lab issues**. Choose **Run workflow** on the default branch, then open **Issues**. Each assignment matches a numbered audit test. Close it when the acceptance criteria pass.

You can run setup again to add missing tickets. It leaves existing issues and closed work alone. The workflow skips the Aquarius Shift organization.
