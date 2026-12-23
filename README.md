# FRDM-MCXA174 LED bring-up example

最小裸機程式，用來在 AM32 bootloader 沒跑起來、LED 沒亮時，先分清楚是
「晶片根本沒啟動」還是「LED 接腳/極性不對」。無 SDK、無時脈初始化
（用 reset 預設 FIRC，不上 PLL），避免 clock init 卡死被誤判成死機。

## 接腳

| LED  | Pin   | 動作 |
|------|-------|------|
| LED0 | P3_18 | GPIO 輸出拉低 |
| LED1 | P3_19 | GPIO 輸出拉低 |
| LED3 | P3_21 | GPIO 輸出拉低 |

- 極性假設 **low active**（拉低點亮，依 KKo 2026-12-23 指示），
  **尚未實機確認**。若 pin 量到 ~0 V 但 LED 不亮，極性相反：
  把 `main.c` 的 `LED_ACTIVE_LOW` 改 0 重編。
- 想確認程式真的在跑（而非輸出 latch 住），把 `LED_BLINK` 改 1，
  三顆 LED 會緩慢閃爍（週期為近似值，未校準）。

## 檔案

- `main.c` — PORT3/GPIO3 clock+reset、PCR MUX(0)=GPIO、拉低三支 pin。
  暫存器位址/位元取自 MCXA174 SDK headers，與 bootloader 的
  `blutil.h: bl_gpio_init()` 同一序列。
- `startup.c` — 向量表（flash 0x0）、Reset handler、.data/.bss 初始化。
- `MCXA174.ld` — Flash 只用 user flash 0x0–0x3DFFF（248K）；
  **0x3E000–0x3FFFF 是 CMPA，不要碰**。SRAM 主區 48K，SP=0x2000C000。
- `Makefile` — arm-none-eabi-gcc。

## 編譯與刷入

```sh
make            # build/led_test.elf / .bin / .hex
make flash      # J-Link (JLinkExe) 刷入 flash 0x0 並執行
```

或用 OpenSDA 拖放 `build/led_test.bin`、或 MCUXpresso 匯入 elf 除錯。
刷入時只寫 0x0 起的 user flash，不要整片 erase 到 CMPA 區。

## 預期現象

上電/reset 後 LED0、LED1、LED3 三顆全亮（常亮）。

## 若不亮，檢查順序

1. **量 pin 電壓**：P3_18/19/21 是否 ~0 V。
   - 是 0 V 但不亮 → 極性相反，`LED_ACTIVE_LOW 0` 重編；或 LED 接腳不是這三支。
   - 不是 0 V（浮接/3.3 V）→ 程式沒跑到 GPIO 設定，往下查。
2. **向量表**：J-Link halt 後看 SP/PC。SP 應為 0x2000C000，
   PC 應在 flash 低位址（main 的無窮迴圈）。PC 在 0xFFFFFFxx 或
   fault handler → 刷入位址或 CMPA boot 設定有問題。
3. **CMPA**：確認刷入工具沒有改寫 0x3E000 起的 CMPA（boot config）。
4. **供電/reset**：量 VDD、RESET 腳位是否被拉住。

## 驗證狀態

- 本機以 clang `--target=arm-none-eabi -mcpu=cortex-m33` + ld.lld
  完整編譯連結通過（-Wall -Wextra 無警告），向量表 SP/Reset 檢查正確。
- **未以 arm-none-eabi-gcc 編譯、未上板驗證**；LED 接腳與極性依指示，
  無 FRDM-MCXA174 電路圖可對照。
