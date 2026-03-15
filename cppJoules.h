#pragma once

// ============================================================
//  cppJoules.h  --  Windows / Intel Power Gadget 3.6 only
//  Merged: EnergyState, CPPJoulesException, RAPLDevice, EnergyTracker
// ============================================================

#ifndef CPP_JOULES_H
#define CPP_JOULES_H

#include <windows.h>

#include <chrono>
#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
#include <exception>
#include <memory>

// ─── DLL export macro ────────────────────────────────────────
//#define EXPOSE_DLL __declspec(dllexport)

// ─── Exception ───────────────────────────────────────────────
class CPPJoulesException : public std::exception
{
    std::string message;
public:
    explicit CPPJoulesException(std::string msg) : message(std::move(msg)) {}
    const char* what() const noexcept override { return message.c_str(); }
};

// ─── EnergyState (plain data holder) ─────────────────────────
struct EnergyState
{
    std::chrono::time_point<std::chrono::system_clock> timestamp;
    std::map<std::string, unsigned long long>          energies;

    EnergyState(
        std::chrono::time_point<std::chrono::system_clock> ts,
        std::map<std::string, unsigned long long>          e)
        : timestamp(ts), energies(std::move(e)) {}
};

// ─── RAPLDevice (Intel Power Gadget 3.6, Windows only) ───────
//  Loads EnergyLib64.dll from System32 at construction time.
//  devices maps  "DomainName-NodeIndex"  →  {nodeIndex, msrIndex}
// 
//class EXPOSE_DLL RAPLDevice

class RAPLDevice
{
public:
    // MSR function-type constants (from Intel Power Gadget SDK)
    static constexpr int MSR_FUNC_POWER = 1;

    // typedef helpers for the Power Gadget function pointers
    using fn_void        = void  (*)(void);
    using fn_bool        = bool  (*)(void);
    using fn_intp        = void  (*)(int*);
    using fn_int_intp    = void  (*)(int, int*);
    using fn_int_wcp     = void  (*)(int, wchar_t*);
    using fn_iidp_ip     = void  (*)(int, int, double*, int*);

    RAPLDevice();
    ~RAPLDevice();

    // Returns raw energy sample for each discovered power domain.
    // Values are cumulative mWh readings from Intel Power Gadget.
    std::map<std::string, unsigned long long> getEnergy();

    // domain name → {nodeIndex, msrIndex}
    std::unordered_map<std::string, std::pair<int,int>> devices;

private:
    HINSTANCE handler   = nullptr;
    bool      initialized = false;   // first ReadSample is a "prime" call
};

// ─── Tracker state ────────────────────────────────────────────
enum TrackerState { UNINITIALIZED, STARTED, STOPPED };

// ─── EnergyTracker ───────────────────────────────────────────

//class EXPOSE_DLL EnergyTracker

class EnergyTracker
{
public:
    EnergyTracker();
    ~EnergyTracker();

    void start();
    void stop();
    void calculate_energy();
    void print_energy()  const;
    void save_csv(const std::string& file) const;

private:
    RAPLDevice*              rapl_device   = nullptr;
    std::vector<EnergyState> energy_readings;
    TrackerState             state         = UNINITIALIZED;

    std::map<std::string, long long> last_calculated_energies;
    float                            last_calculated_time = 0.f;
};

#endif // CPP_JOULES_H
