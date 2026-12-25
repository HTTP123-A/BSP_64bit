// monitor_read.h - did the list of screen sizes come from the monitor? Set by facade.cpp modes(), asked by clean/own/mission/stored_size.h when options.txt
// is read. false: a hidden run or a system that does not say its sizes; nobody then knows what is too large.
#pragma once
namespace x32::video { inline bool g_monitorRead = false; }
