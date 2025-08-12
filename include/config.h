#pragma once

// How much CPM is equal to 1 uSv/h
#define USVH_PER_CPM 151.f 

// Logging period in milliseconds
#define LOG_PERIOD 1000    
// Sample count of quick measurement buffer
#define QUICK_LOG_COUNT 15 

// The average amount of radiation in your area (uSv/h)
#define AVERAGE_BACKGROUND_RADIATION 0.2f
// The amount of radiation after which the probablity of health complications significantly increases (uSv)
#define DANGEROUS_DOSE 100000.f 