#include "scheduler.h"

static sTask SCH_tasks_G[SCH_MAX_TASKS];
static uint32_t SCH_count = 0;
static uint32_t next_task_id = 1;

void SCH_Init(void) {
    SCH_count = 0;
    next_task_id = 1;
    for (uint32_t i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_tasks_G[i].pTask = 0;
        SCH_tasks_G[i].Delay = 0;
        SCH_tasks_G[i].Period = 0;
        SCH_tasks_G[i].RunMe = 0;
        SCH_tasks_G[i].TaskID = 0;
    }
}

uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD) {
    if (pFunction == 0 || SCH_count >= SCH_MAX_TASKS) {
        return 0;
    }

    HAL_NVIC_DisableIRQ(TIM2_IRQn);

    uint32_t pos = 0;
    uint32_t rem_delay = DELAY;

    while (pos < SCH_count && rem_delay >= SCH_tasks_G[pos].Delay) {
        rem_delay -= SCH_tasks_G[pos].Delay;
        pos++;
    }

    for (uint32_t i = SCH_count; i > pos; i--) {
        SCH_tasks_G[i] = SCH_tasks_G[i - 1];
    }

    uint32_t id = next_task_id++;
    if (next_task_id == 0) {
        next_task_id = 1;
    }

    SCH_tasks_G[pos].pTask = pFunction;
    SCH_tasks_G[pos].Delay = rem_delay;
    SCH_tasks_G[pos].Period = PERIOD;
    SCH_tasks_G[pos].RunMe = (pos == 0 && rem_delay == 0) ? 1 : 0;
    SCH_tasks_G[pos].TaskID = id;
    SCH_count++;

    if (pos + 1 < SCH_count) {
        SCH_tasks_G[pos + 1].Delay -= rem_delay;
    }

    HAL_NVIC_EnableIRQ(TIM2_IRQn);
    return id;
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID == 0 || SCH_count == 0) {
        return 0;
    }

    HAL_NVIC_DisableIRQ(TIM2_IRQn);

    uint32_t pos = SCH_count;
    for (uint32_t i = 0; i < SCH_count; i++) {
        if (SCH_tasks_G[i].TaskID == taskID) {
            pos = i;
            break;
        }
    }

    if (pos == SCH_count) {
        HAL_NVIC_EnableIRQ(TIM2_IRQn);
        return 0;
    }

    if (pos + 1 < SCH_count) {
        SCH_tasks_G[pos + 1].Delay += SCH_tasks_G[pos].Delay;
        if (pos == 0 && SCH_tasks_G[pos + 1].Delay == 0) {
            SCH_tasks_G[pos + 1].RunMe = 1;
        }
    }

    for (uint32_t i = pos; i < SCH_count - 1; i++) {
        SCH_tasks_G[i] = SCH_tasks_G[i + 1];
    }

    SCH_count--;
    SCH_tasks_G[SCH_count].pTask = 0;
    SCH_tasks_G[SCH_count].Delay = 0;
    SCH_tasks_G[SCH_count].Period = 0;
    SCH_tasks_G[SCH_count].RunMe = 0;
    SCH_tasks_G[SCH_count].TaskID = 0;

    HAL_NVIC_EnableIRQ(TIM2_IRQn);
    return 1;
}

void SCH_Update(void) {
    if (SCH_count == 0) {
        return;
    }
    if (SCH_tasks_G[0].Delay > 0) {
        SCH_tasks_G[0].Delay--;
    }
    if (SCH_tasks_G[0].Delay == 0) {
        SCH_tasks_G[0].RunMe = 1;
    }
}

void SCH_Dispatch_Tasks(void) {
    while (SCH_count > 0 && SCH_tasks_G[0].RunMe > 0) {
        HAL_NVIC_DisableIRQ(TIM2_IRQn);

        sTask current_task = SCH_tasks_G[0];

        for (uint32_t i = 0; i < SCH_count - 1; i++) {
            SCH_tasks_G[i] = SCH_tasks_G[i + 1];
        }
        SCH_count--;
        SCH_tasks_G[SCH_count].pTask = 0;
        SCH_tasks_G[SCH_count].Delay = 0;
        SCH_tasks_G[SCH_count].Period = 0;
        SCH_tasks_G[SCH_count].RunMe = 0;
        SCH_tasks_G[SCH_count].TaskID = 0;

        if (SCH_count > 0 && SCH_tasks_G[0].Delay == 0) {
            SCH_tasks_G[0].RunMe = 1;
        }

        HAL_NVIC_EnableIRQ(TIM2_IRQn);

        if (current_task.pTask != 0) {
            (*current_task.pTask)();
        }

        if (current_task.Period > 0) {
            SCH_Add_Task(current_task.pTask, current_task.Period, current_task.Period);
        }
    }
}
