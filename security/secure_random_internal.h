#ifndef SECURITY_SECURE_RANDOM_INTERNAL_H
#define SECURITY_SECURE_RANDOM_INTERNAL_H

#include "vex.h"
#include "security/secure_random.h"

/**
 * Private state for SecureRandom.
 *
 * u64 draws - count of draws issued (telemetry)
 */
struct SecureRandomData {
    u64 draws;
};

#endif
