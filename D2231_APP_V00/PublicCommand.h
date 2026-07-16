/*
 * PublicCommand.h
 *
 *  Created on: 2025-12-23
 *      Author: ThinkPad
 */

#ifndef PUBLICCOMMAND_H_
#define PUBLICCOMMAND_H_
#include "Gloable_Schema.h"

//#define Version1    "0A202601"
//#define Version2    "26010000"//增加读版本功能
//#define Version2    "26041501"//测试信息增加样本状态

//整机复位后转盘2，3转至1点
#define VERSIONMAINLEN		"0A"
#define VERSIONMAIN			"V1.0.4_HW2"

void PublicCommand(char *buff);

#endif /* PUBLICCOMMAND_H_ */
