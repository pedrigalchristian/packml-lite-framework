/**
 * @file cyclicfb.h
 * @brief Base class for anything that runs once per control-loop cycle.
 *
 * Modeled on a PLC "cyclic function block": Initialize() runs once at
 * start-up and CyclicLogic() runs every pass of loop().
 *
 * @author Christian Pedrigal
 */
#pragma once
#ifndef PLF_CYCLICFB_H
#define PLF_CYCLICFB_H

namespace plf {

/** @brief Interface for blocks that are scanned every loop cycle. */
class CyclicFB {
    public:
        const char* name = nullptr; ///< Optional name for logs and displays.
        bool error = false;         ///< Set when the block has faulted.
        /** @brief Work done on every cycle. */
        virtual void CyclicLogic() {}
        /** @brief One-time set-up before the first cycle. */
        virtual void Initialize() {}
};

} // namespace plf

#endif
