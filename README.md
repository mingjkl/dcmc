## 一、项目结构概览

```
├── Core/Src
│   ├── main.c          // 系统初始化、RTOS 线程创建与调度
│   ├── action.c        // 底层 IO／ADC 封装与状态采集
│   └── ctrl_logic.c    // 门控电机状态机与保护逻辑
└── Core/Inc
    ├── main.h
    ├── action.h
    └── ctrl_logic.h
```

* **main.c**：负责 MCU 外设初始化并创建 **4 条**线程。

  | 线程符号          | 对应函数               | 周期 / 任务  | 说明                          |
  | ------------- | ------------------ | -------- | --------------------------- |
  | `defaultTask` | `StartDefaultTask` | 10 ms 空转 | 保持 RTOS 调度活跃                |
  | `mainTask`    | `monitorTask`      | 1 ms 周期  | 状态采集、过流监测、自动动作监控            |
  | `debugTask`   | `testTask`         | 10 ms 周期 | 调试按键或 UART 命令处理             |
  | `logicTask`   | `logic_task`       | 1 ms 周期  | 执行 `main_ctrl_logic()` 主状态机 |

* **action.c**：

  * GPIO／LED／继电器／电机动作封装；
  * 按键与接点消抖检测，维护 `status_data` 与 `status_data_last`；
  * 双 ADC 采样：VIN & 电流阈值（ADC1）+ 前后电机电流（ADC2），并带均值滤波；
  * 过流采样延迟机制 `cur_sample_delay_cnt` 防止启动浪涌误判；
  * 提供故障输出 `fault_out_set()` 与门状态指示 `door_status_led_set()`。

* **ctrl\_logic.c**：

  * 全局 `work_logic_mode` 状态机与前后门 `motor_status_s`；
  * 关键逻辑函数

    * `main_ctrl_logic()` —— 初始化 → 正常运行 → 空调断开 3 态闭环；
    * `motor_cur_monitor()` —— 1 ms 过流检测，触发电机堵转锁定；
    * `door_auto_action_monitor()` —— 在 **NORMAL** 且空调接点吸合时，若任意门保持打开累计 30 min，则自动回到 `INIT` 重新自检；
    * `motor_fault_monitor()` / `wait_ready_mode_timeout_monitor()` 已保留但当前未在任务中调用。

---

## 二、运行流程

1. **上电启动**

   * `HAL_Init` ➝ 外设 Init ➝ 启动 RTOS；
   * `monitorTask` 首次调用 `status_init()` 采集基线状态；

2. **初始化 `WORK_LOGIC_MODE_INIT`**

   * `logicTask` 执行 `main_ctrl_logic()`：

     * **循环 3 次**尝试门全开/全关，以提前触发可能的过流；
     * 结束后直接切换到 `WORK_LOGIC_MODE_NORMAL`。

3. **正常运行 `WORK_LOGIC_MODE_NORMAL`**

   * `monitorTask` 1 ms 周期：

     * 过流监测 → 堵转锁定；
     * 自动关门监控 → 满 30 min 转回 `INIT`；
     * DOOR\_STATUS\_LED 指示门状态。
   * `logicTask` 根据空调接点与前/后门按键变化执行互锁开关；

4. **空调断开 `WORK_LOGIC_AIRC_DISCONN`**

   * 检测到接点断开后立即门全开，等待重新接入后回 `NORMAL`；
   * 若在此模式触发过流，将置 `WORK_LOGIC_MODE_INIT_FAIL`（目前主循环未对该状态做处理，属保留功能）。

5. **故障处理**

   * 触发过流 ➝ 电机立即停转并置 `is_oc_lock = true`；
   * 在 `NORMAL` 模式下同时拉高 `FAULT_OUT`；
   * 下一次按键动作会先自动解锁并按记录方向补偿一次。

---

## 三、工作模式枚举与实际使用

| 枚举值                                                  | 当前代码作用                           |
| ---------------------------------------------------- | -------------------------------- |
| `WORK_LOGIC_MODE_INIT`                               | 上电自检＋三轮开/关尝试；完成后转 `NORMAL`       |
| `WORK_LOGIC_MODE_NORMAL`                             | 正常互锁逻辑、过流保护、30 min 自动复位          |
| `WORK_LOGIC_AIRC_DISCONN`                            | 空调接点断开后门保持全开；接点恢复即回 `INIT`       |
| `WORK_LOGIC_MODE_INIT_FAIL`                          | 仅由过流在 `AIRC_DISCONN` 中触发；主循环暂未处理 |
| `WORK_LOGIC_MODE_WAIT_READY`、`WORK_LOGIC_MODE_ERROR` | 相关代码已注释，暂未启用                     |

> **提示**：如需引入 `INIT_FAIL / ERROR / WAIT_READY` 路径，需补充对应状态处理，否则可能停留在无监控的状态。

---

## 四、关键定时与阈值

| 符号                                        | 值               | 含义           |
| ----------------------------------------- | --------------- | ------------ |
| `MOTOR_BRAKE_TIME_MS`                     | 200 ms          | 电机停转硬刹车时间    |
| `EM_UNLOCK_TIME_MS`                       | 200 ms          | 电磁锁解锁后延时启动电机 |
| `ADC1_FILTER_TIMES` / `ADC2_FILTER_TIMES` | 20 / 200 次      | ADC 均值滤波长度   |
| `AUTO_CLOSE_TIME`                         | 1800 s (30 min) | 自动关门计时       |

---

### 过流保护流程

1. 过流判定：`motor_cur_monitor()` 比较实时电流 > `set_cur_threshold`；
2. 立即 `motorX_stop()` + 置 `is_oc_lock = true`，并记录解锁方向；
3. `NORMAL` 模式下拉高故障输出；
4. 下一次按键变化先 `oc_unlock()`、清故障、再自动补偿。

---

> **版本日期：2025‑07‑17**
