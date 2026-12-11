/*
 * Copyright (c) 2026 Juan Manuel Cruz <jcruz@fi.uba.ar>.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from
 *    this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
 * STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
 * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 * @author : Juan Manuel Cruz <jcruz@fi.uba.ar> <jcruz@frba.utn.edu.ar>
 */

#ifndef BOARD_H_
#define BOARD_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions *******************************************/

/********************** macros ***********************************************/
#define ZERO				(0)

#define NUCLEO_F103RC		(0)
#define NUCLEO_F303K8		(1)
#define NUCLEO_F401RE		(2)
#define NUCLEO_F446RE		(3)
#define NUCLEO_F413ZH		(4)
#define NUCLEO_F429ZI		(5)
#define NUCLEO_F439ZI		(6)
#define NUCLEO_F767ZI		(7)
#define STM32F407G_DISC1	(8)
#define STM32F429I_DISC1	(9)

#define BOARD (NUCLEO_F103RC)

/* STM32 Nucleo Boards - 32 Pins */
#if (BOARD == NUCLEO_F303K8)

#endif

/* STM32 Nucleo Boards - 64 Pins */
#if ((BOARD == NUCLEO_F103RC) || (BOARD == NUCLEO_F401RE) || (BOARD == NUCLEO_F446RE))

#define BTN_A_PIN		B1_Pin
#define BTN_A_PORT		B1_GPIO_Port
#define BTN_A_PRESSED	GPIO_PIN_RESET
#define BTN_A_HOVER		GPIO_PIN_SET

// BOTON VERDE D2
#define BTN_GREEN_PIN         GPIO_PIN_10
#define BTN_GREEN_PORT        GPIOA
#define BTN_GREEN_PRESSED     GPIO_PIN_RESET
#define BTN_GREEN_HOVER       GPIO_PIN_SET

// BOTON ROJO D4
#define BTN_RED_PIN           GPIO_PIN_5
#define BTN_RED_PORT          GPIOB
#define BTN_RED_PRESSED       GPIO_PIN_RESET
#define BTN_RED_HOVER         GPIO_PIN_SET

// BOTON AMARILLO D5
#define BTN_YELLOW_PIN        GPIO_PIN_4
#define BTN_YELLOW_PORT       GPIOB
#define BTN_YELLOW_PRESSED    GPIO_PIN_RESET
#define BTN_YELLOW_HOVER      GPIO_PIN_SET

// BOTON AZUL D10
#define BTN_BLUE_PIN          GPIO_PIN_6
#define BTN_BLUE_PORT         GPIOB
#define BTN_BLUE_PRESSED      GPIO_PIN_RESET
#define BTN_BLUE_HOVER        GPIO_PIN_SET

// BOTON DEL JOYSTICK (SW) A3 -> "volver" (ESC) del menu
#define BTN_JOY_PIN           GPIO_PIN_0
#define BTN_JOY_PORT          GPIOB
#define BTN_JOY_PRESSED       GPIO_PIN_RESET
#define BTN_JOY_HOVER         GPIO_PIN_SET

// JOYSTICK EJE X: A1 (PA1 = ADC1_IN1). Poner en 1 si izquierda/derecha quedan invertidas
#define JOY_X_INVERTED        (0)

// LCD 16x2 con backpack I2C (PCF8574) en I2C1 remapeado: SCL = PB8 (D15), SDA = PB9 (D14)
// Direccion de 7 bits 0x27 (PCF8574) o 0x3F (PCF8574A), desplazada 1 bit para la HAL
//#define LCD_I2C_ADDR          (0x27 << 1)

// LCD 16x2 en modo paralelo de 4 bits (6 pines GPIO libres)
#define LCD_RS_PIN            GPIO_PIN_4
#define LCD_RS_PORT           GPIOA

#define LCD_EN_PIN            GPIO_PIN_1
#define LCD_EN_PORT           GPIOC

#define LCD_D4_PIN            GPIO_PIN_0
#define LCD_D4_PORT           GPIOC

#define LCD_D5_PIN            GPIO_PIN_7
#define LCD_D5_PORT           GPIOA

#define LCD_D6_PIN            GPIO_PIN_6
#define LCD_D6_PORT           GPIOA

#define LCD_D7_PIN            GPIO_PIN_2
#define LCD_D7_PORT           GPIOC

#define BTN_PRESSED		BTN_A_PRESSED
#define BTN_HOVER		BTN_A_HOVER

#define LED_A_PIN		LD2_Pin
#define LED_A_PORT		LD2_GPIO_Port
#define LED_A_ON		GPIO_PIN_SET
#define LED_A_OFF		GPIO_PIN_RESET

#define LED_ON			LED_A_ON
#define LED_OFF			LED_A_OFF

// LED VERDE D6
#define LED_GREEN_PIN		GPIO_PIN_10
#define LED_GREEN_PORT		GPIOB
#define LED_GREEN_ON		GPIO_PIN_SET
#define LED_GREEN_OFF		GPIO_PIN_RESET

// LED ROJO D7
#define LED_RED_PIN		    GPIO_PIN_8
#define LED_RED_PORT		GPIOA
#define LED_RED_ON		    GPIO_PIN_SET
#define LED_RED_OFF		    GPIO_PIN_RESET

// LED AMARILLO D8
#define LED_YELLOW_PIN		GPIO_PIN_9
#define LED_YELLOW_PORT		GPIOA
#define LED_YELLOW_ON		GPIO_PIN_SET
#define LED_YELLOW_OFF		GPIO_PIN_RESET

// LED AZUL D9
#define LED_BLUE_PIN		GPIO_PIN_7
#define LED_BLUE_PORT		GPIOC
#define LED_BLUE_ON		    GPIO_PIN_SET
#define LED_BLUE_OFF		GPIO_PIN_RESET

#endif

/* STM32 Nucleo Boards - 144 Pins */
#if ((BOARD == NUCLEO_F413ZH) || (BOARD == NUCLEO_F429ZI) || (BOARD == NUCLEO_F439ZI) || (BOARD == NUCLEO_F767ZI))

#define BTN_A_PIN		USER_Btn_Pin
#define BTN_A_PORT		USER_Btn_GPIO_Port
#define BTN_A_PRESSED	GPIO_PIN_SET
#define BTN_A_HOVER		GPIO_PIN_RESET

#define LED_A_PIN		LD1_Pin
#define LED_A_PORT		LD1_GPIO_Port
#define LED_A_ON		GPIO_PIN_SET
#define LED_A_OFF		GPIO_PIN_RESET

#endif

/* STM32 Discovery Kits */
#if ((BOARD == STM32F407G_DISC1) || (BOARD == STM32F429I_DISC1))

#define BTN_A_PIN		B1_Pin
#define BTN_A_PORT		B1_GPIO_Port
#define BTN_A_PRESSED	GPIO_PIN_SET
#define BTN_A_HOVER		GPIO_PIN_RESET

#define LED_A_PIN		LD3_Pin
#define LED_A_PORT		LD3_GPIO_Port
#define LED_A_ON		GPIO_PIN_SET
#define LED_A_OFF		GPIO_PIN_RESET

#endif

/********************** typedef **********************************************/

/********************** external data declaration ****************************/

/********************** external functions declaration ***********************/

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* BOARD_H_ */

/********************** end of file ******************************************/
