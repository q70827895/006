#include "Compressor.h"

Compressor::Compressor(std::string id_, std::string name_)
    : id_(std::move(id_)), name_(std::move(name_))
{
}

void Compressor::setState(CompressorState s)
{
    state_ = s;
}

std::string Compressor::stateNameRu() const
{
    switch (state_)
    {
    case CompressorState::RUNNING: return "РАБОТАЕТ";
    case CompressorState::ALARM:  return "АВАРИЯ";
    case CompressorState::STOPPED:
    default:                      return "ОСТАНОВЛЕН";
    }
}

std::string Compressor::stateNameCn() const
{
    switch (state_)
    {
    case CompressorState::RUNNING: return "运行";
    case CompressorState::ALARM:  return "报警";
    case CompressorState::STOPPED:
    default:                      return "停止";
    }
}

bool Compressor::sample(std::mt19937& rng)
{
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    const double roll = dist(rng);

    CompressorState next = CompressorState::RUNNING;
    if (roll < 0.10)
        next = CompressorState::ALARM;       // 10 % — авария
    else if (roll < 0.15)
        next = CompressorState::STOPPED;     // 5 % — остановлен

    const bool changed = (next != state_);
    state_ = next;
    return changed;
}
