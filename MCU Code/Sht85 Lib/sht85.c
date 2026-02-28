//==============================================================================
// S E N S I R I O N   AG,  Laubisruetistr. 50, CH-8712 Staefa, Switzerland
//==============================================================================
// Project   :  SHT85 Sample Code
// File      :  sht85.c
// Author    :  RFU
// Date      :  17-Mai-2018
// Controller:  STM32F100RB
// IDE       :  �Vision V5.25.2.0
// Compiler  :  Armcc
// Brief     :  Sensor Layer: Implementation of functions for sensor access.
//==============================================================================

//#include "sht85.h"
//#include "stm32f1xx_hal_i2c.h"
//#include "sht85.h"

#define CRC_POLYNOMIAL  0x131 // P(x) = x^8 + x^5 + x^4 + 1 = 100110001
#define I2C_ADDR        0x44

extern I2C_HandleTypeDef hi2c1;


//------------------------------------------------------------------------------
etError SHT85_ReadSerialNumber(uint32_t* serialNumber)
{
  etError error; // error code
  uint16_t serialNumWords[2];
  
  // write "read serial number" command
  error = WriteCommand(CMD_READ_SERIALNBR);  
  
  // if no error, read serial number words
  error = Read4BytesAndCrc(&serialNumWords, 10);

  // if no error, calc serial number as 32-bit integer
  if(error == NO_ERROR) {
    *serialNumber = (serialNumWords[0] << 16) | serialNumWords[1];
  }
  
  return error;
}

//------------------------------------------------------------------------------
etError SHT85_ReadStatus(uint16_t* status)
{
  etError error; // error code

  // if no error, write "read status" command
  error = WriteCommand(CMD_READ_STATUS);
  
  // if no error, read status
  error = Read2BytesAndCrc(status, 10);
  
  return error;
}

//------------------------------------------------------------------------------
etError SHT85_ClearAllAlertFlags(void)
{
  etError error; // error code
  
  // write clear status register command
  error = WriteCommand(CMD_CLEAR_STATUS);
  
  return error;
}

//------------------------------------------------------------------------------
etError SHT85_SingleMeasurment(float* temperature, float* humidity,
                               etSingleMeasureModes measureMode,
                               uint8_t timeout)
{
  etError  error;           // error code
  uint16_t buffer[2];    
  
  
  // start measurement
  error = WriteCommand((etCommands)measureMode);
  
  // if no error, wait until measurement ready
  if(error == NO_ERROR) {
    // poll every 1ms for measurement ready until timeout
    while(timeout--) {
      // check if the measurement has finished
      
      // if measurement has finished -> exit loop
      if(error == NO_ERROR) break;
      
      // delay 1ms
     	HAL_Delay(1);
    }
    
    // check for timeout error
    if(timeout == 0) {
      error = TIMEOUT_ERROR;
    }
  }
  
  // if no error, read temperature and humidity raw values
  if(error == NO_ERROR) {
    error |= Read4BytesAndCrc(&buffer, 10);
  }
  
  
  // if no error, calculate temperature in �C and humidity in %RH
  if(error == NO_ERROR) {
    *temperature = CalcTemperature(buffer[0]);
    *humidity = CalcHumidity(buffer[1]);
  }
  
  return error;
}

//------------------------------------------------------------------------------
etError SHT85_StartPeriodicMeasurment(etPeriodicMeasureModes measureMode)
{
  etError error; // error code
    
  // if no error, start periodic measurement 
  error = WriteCommand((etCommands)measureMode);
    
  return error;
}


//------------------------------------------------------------------------------
etError SHT85_StopPeriodicMeasurment(void)
{
  etError error; // error code
  
  // if no error, write breake command
  error = WriteCommand(CMD_BREAK);

  
  return error;
}


//------------------------------------------------------------------------------
etError SHT85_ReadMeasurementBuffer(float* temperature, float* humidity)
{
  etError  error;        // error code

  uint16_t buffer[2];
  
 
  error = WriteCommand(CMD_FETCH_DATA);
  // if no error, read measurements
  error = Read4BytesAndCrc(&buffer, 10);

  
  // if no error, calculate temperature in �C and humidity in %RH
  if(error == NO_ERROR) {
    *temperature = CalcTemperature(buffer[0]);
    *humidity = CalcHumidity(buffer[1]);
  }

  
  return error;
}

//------------------------------------------------------------------------------
etError SHT85_EnableHeater(void)
{
  etError error; // error code
  
  // if no error, write heater enable command
  error = WriteCommand(CMD_HEATER_ENABLE);

  
  return error;
}

//------------------------------------------------------------------------------
etError SHT85_DisableHeater(void)
{
  etError error; // error code
  
  // if no error, write heater disable command
  if(error == NO_ERROR) {
    error = WriteCommand(CMD_HEATER_DISABLE);
  }
  
  
  return error;
}

//------------------------------------------------------------------------------
etError SHT85_SoftReset(void)
{
  etError error; // error code
  
  // write reset command
  error  = WriteCommand(CMD_SOFT_RESET);
  
  // if no error, wait 50 ms after reset
  if(error == NO_ERROR) {
    HAL_Delay(50);
  }
  
  return error;
}





//------------------------------------------------------------------------------
static etError WriteCommand(etCommands command)
{
  etError error; // error code
  
  uint8_t cmd[2];
  cmd[0]=(uint8_t)(command >> 8);
  cmd[1]=(uint8_t)(command & 0xFF);

	error = HAL_I2C_Master_Transmit(&hi2c1, I2C_ADDR,cmd,2,10);
  
  return error;
}

//------------------------------------------------------------------------------
static etError Read2BytesAndCrc(uint16_t* data, uint8_t timeout)
{
  etError error;    // error code
  uint8_t bytes[3]; // read data array
  uint8_t checksum; // checksum byte
  
  // read two data bytes and one checksum byte
	HAL_I2C_Master_Receive(&hi2c1,I2C_ADDR,bytes,3,timeout);

  // verify checksum
  error = CheckCrc(bytes, 2, bytes[2]);
  
  // combine the two bytes to a 16-bit value
  *data = (bytes[0] << 8) | bytes[1];
  
  return error;
}

//------------------------------------------------------------------------------
static etError Read4BytesAndCrc(uint16_t* data, uint8_t timeout)
{
  etError error;    // error code
  uint8_t bytes[6]; // read data array
  uint8_t checksum; // checksum byte
  
  // read two data bytes and one checksum byte
	HAL_I2C_Master_Receive(&hi2c1,I2C_ADDR,bytes,6,timeout);

  // verify checksum
  error = CheckCrc(bytes, 2, bytes[2]);
  error |= CheckCrc(bytes+3, 2, bytes[5]);
  
  // combine the two bytes to a 16-bit value
  data[0] = (bytes[0] << 8) | bytes[1];
  data[1] = (bytes[3] << 8) | bytes[4];
  
  return error;
}


//------------------------------------------------------------------------------
static uint8_t CalcCrc(uint8_t data[], uint8_t nbrOfBytes)
{
  uint8_t bit;        // bit mask
  uint8_t crc = 0xFF; // calculated checksum
  uint8_t byteCtr;    // byte counter
  
  // calculates 8-Bit checksum with given polynomial
  for(byteCtr = 0; byteCtr < nbrOfBytes; byteCtr++) {
    crc ^= (data[byteCtr]);
    for(bit = 8; bit > 0; --bit) {
      if(crc & 0x80) {
        crc = (crc << 1) ^ CRC_POLYNOMIAL;
      } else {
        crc = (crc << 1);
      }
    }
  }
  
  return crc;
}

//------------------------------------------------------------------------------
static etError CheckCrc(uint8_t data[], uint8_t nbrOfBytes, uint8_t checksum)
{
  // calculates 8-Bit checksum
  uint8_t crc = CalcCrc(data, nbrOfBytes);
  
  // verify checksum
  return (crc != checksum) ? CHECKSUM_ERROR : NO_ERROR;
}

//------------------------------------------------------------------------------
static float CalcTemperature(uint16_t rawValue)
{
  // calculate temperature [�C]
  // T = -45 + 175 * rawValue / (2^16-1)
  return 175.0f * (float)rawValue / 65535.0f - 45.0f;
}

//------------------------------------------------------------------------------
static float CalcHumidity(uint16_t rawValue)
{
  // calculate relative humidity [%RH]
  // RH = rawValue / (2^16-1) * 100
  return 100.0f * (float)rawValue / 65535.0f;
}
