
## 一、项目结构概览

```
├── Core/Src
│   ├── main.c          // 系统初始化、任务创建与调度
│   ├── action.c        // 底层 IO 与 ADC 抽象封装
│   └── ctrl_logic.c    // 门控电机逻辑和状态机
└── Core/Inc
    ├── main.h
    ├── action.h
    └── ctrl_logic.h
```

* **main.c**：STM32 HAL 外设初始化 + CMSIS-RTOS 线程创建，四个线程协同工作。
* **action.c**：对 LED、继电器（EM）、电机、按键和 ADC 进行封装；维护全局 `status_data`，提供状态更新与滤波、触发检测等一系列底层 API。
* **ctrl\_logic.c**：基于 action 模块提供的状态和动作接口，实现门的开关逻辑，包括初始化、自检、自动关门、过流监测与故障处理等。
---

## 二、模块职责详解

### 1. main.c：系统启动与任务调度

* **外设初始化**

  * GPIO、ADC1/ADC2、USART1 初始化，UART 中断使能。
* **线程创建**

  * `defaultTask`：空闲循环，仅做 osDelay(10)。
  * `monitorTask`：1 ms 周期，更新 `status_data`、电流监测、门状态灯与自动关门逻辑。
  * `testTask`：10 ms 周期，根据工作模式(`work_mode`)处理按键或 UART 命令。
  * `logicTask`：1 ms 周期，执行主控逻辑 `main_ctrl_logic()`。
* **工作模式切换**

  * 普通模式、调试按键模式、调试 UART 模式由全局 `work_mode` 决定。用于正常模式和测试模式之间的切换。;

### 2. action.c：底层硬件抽象

* **GPIO 与 LED/继电器控制**

  * `flash_led_set()`、`fcn_led1_set()`、`em1_enable_set()`、`em2_enable_set()` 等。
* **电机驱动与缓停**

  * `motor1_forward()`、`motor1_reverse()`、`motor1_stop()`；调用 osDelay 实现刹车时间(My定义200 ms)。
* **按键与接点消抖**

  * `io_level_filt()` 读取多次 GPIO，判定稳定电平；`get_keyX_state()`、`is_keyX_trigger()` 实现边沿检测。
* **ADC 采样与滤波**

  * 双通道采样函数 `adc1_get_value_2ch()`、`adc2_get_value_2ch()`，以及滤波封装 `vin_and_set_cur_threshold_updata()`、`motor1_cur_and_motor2_cur_updata()`。
* **数值换算**

  * `adc_to_cur()`、`adc_to_vin()`、`adc_to_set_cur_threshold()` 将原始 ADC 值转换为 mA、V 等实际物理量。;

### 3. ctrl\_logic.c：门控逻辑与状态机

* **状态变量**

  * `work_logic_mode`：INIT、WAIT\_READY、NORMAL、INIT\_FAIL、AIRC\_DISCONN、ERROR 等模式；
  * `front_motor`、`rear_motor`：记录当前方向、是否工作、超时、过流锁定等状态。
* **核心函数**

  * `main_ctrl_logic()`：根据当前模式执行一系列动作，如初始化阶段反复开/关门，自检通过后切换到 NORMAL；NORMAL 时根据空调接点与接口按键触发做门开关互斥逻辑；断电重连、故障清除等。
  * `motor_cur_monitor()`：1 ms 调用，对比电机电流与阈值，判断过流并切换锁定方向或触发故障输出。
  * `motor_fault_monitor()`：监测电机运行超时，结合门限接点判断是否出现输出故障。
  * `door_auto_action_monitor()`：在 NORMAL 模式下，若门开且空调接点吸合持续 30 min，则自动回到 INIT 重启流程。

---

## 三、运行流程与协作

1. **上电**

   * `main()` 中 HAL\_Init → 外设 Init → 创建线程 → osKernelStart。
   * `defaultTask` 空转；`monitorTask` 立刻调用 `status_init()` 采集初始按键/接点状态。
2. **初始化阶段**

   * `logicTask` 调用 `main_ctrl_logic()`，在 `WORK_LOGIC_MODE_INIT` 模式下，3 次按空调接点状态反复执行开/关门动作，并闪烁功能 LED；最后切到 NORMAL。
3. **正常运行**

   * `monitorTask` 每 1 ms 更新状态并调用 `motor_cur_monitor()` 与 `door_auto_action_monitor()`；
   * `logicTask` 每 1 ms 响应接口按键或空调接点变化执行开/关门；
   * `testTask` 并行监听按键或 UART 命令，支持调试模式下直接调用底层动作。
4. **故障与自恢复**

   * 过流或超时触发故障锁定，输出故障信号；
   * 可以通过接口按键或 UART 命令清除锁定并重新执行解锁动作。

---


## 四、工作模式状态机详解

---

1. **工作模式枚举**

    | 状态名                          | 含义                   |
    | ---------------------------- | -------------------- |
    | `WORK_LOGIC_MODE_INIT`       | 系统初始化，进行门限位检测与初始开关动作 |
    | `WORK_LOGIC_MODE_WAIT_READY` | 等待“就绪”状态：确认门与空调接触器状态 |
    | `WORK_LOGIC_MODE_NORMAL`     | 正常运行：响应按键、门开关、监测超时等  |
    | `WORK_LOGIC_AIRC_DISCONN`    | 空调接触器断开：保持门全开状态      |
    | `WORK_LOGIC_MODE_INIT_FAIL`  | 初始化失败：重试或进入错误        |
    | `WORK_LOGIC_MODE_ERROR`      | 错误模式：初始化失败重试多次后锁定    |

---
2. **状态间迁移关系**

   * `INIT` → `WAIT_READY`：检测到门未到位时进入；
   * `WAIT_READY` → `NORMAL`：门与空调接触器状态符合要求时进入；(已注释此流程，直接进入 NORMAL)；
   * `NORMAL` → `AIRC_DISCONN`：空调接触器断开时进入；
   * `NORMAL` → `INIT_FAIL`：电机过流或门限位不一致时进入；
   * `AIRC_DISCONN` → `NORMAL`：空调重新接入时进入；
   * `INIT_FAIL` → `ERROR`：重试次数超过 3 次后进入；
   * `ERROR` → `INIT`：通过按键或 UART 命令清除错误后重新初始化。

---

3. **各状态进入条件**

* **INIT**

  * 系统上电或收到自动重置命令，即刻进入初始化。
* **WAIT\_READY**

  * 在 INIT 中检测到有一侧门未到位时，转入此等待状态，等待门全部到位或超时。代码中注释掉了此流程，直接进入 NORMAL。
* **NORMAL**

  * 完成 INIT 初始化后自动进入；
  * 从 WAIT\_READY 检测到门与空调接触器状态都符合要求时进入；（已关闭此流程，直接进入 NORMAL）
  * 从 AIRC\_DISCONN 中空调重新接入时进入。
* **AIRC\_DISCONN**

  * 在 NORMAL 运行时检测到空调接触器断开时进入，保持门全开。
* **INIT\_FAIL**

  * 在 NORMAL 或 AIRC\_DISCONN 中检测到电机过流（输出故障）时进入；
  * 在 WAIT\_READY 超时且门与空调接触器状态不一致时进入。
* **ERROR**

  * 在 INIT\_FAIL 模式下，重试次数达到 3 次仍未成功时进入；

---
