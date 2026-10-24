#pragma once
#include <stdint.h>
#include <cstddef>
#include "Core//StaticQueue.hpp"
#include "Domain/Event/ButtonEventId.hpp"
#include "Composition/CompositionRoot.hpp"

#ifdef __cplusplus
extern "C" {
#endif

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin);

#ifdef __cplusplus
}
#endif
