# v2
## Changed
- Engine split into cube, tables, result, solver2 and solver3 headers.
- Fixed 3x3 peak storage (was 0) and maximum depth; added setup and total time.
- Time and node limits via environment variables.
- Fixed the read-only ref type in Cube3D.tsx; controls lock during playback; 3x3 centres cannot be painted.
- Restyled interface, logo, icons, full algorithm names; phase columns only for 3x3.
- Dockerfile; backend serves the built frontend.
## Test report (Linux, g++)
Passed: C++ tests, 2 geometry tests, 36-turn sync, engine service checks, Python compile.
Not run: API tests, TypeScript check, frontend build, browser/visual checks, Docker build, CMake, PowerShell.
## Not done
Disk caching, depth limit, component/playback/browser tests, package-lock.json, script changes and verification.

# v2.1
- Tests use generous limits for correctness, with separate node-limit and time-limit tests.
- Smart Solver reports the algorithm it ran.
- Windows scripts check prerequisites and startup errors.
- Clearer message for invalid requests; Docker health check and signal handling; README rewritten.
- The v2 test report above applies to v2 only.
