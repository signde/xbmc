#pragma once
#include <string>
class CDataCacheCore
{
public:
  void SetVideoFELStatus(const std::string& value, bool isActive = false)
  {
    status = value;
    active = isActive;
  }
  std::string status;
  bool active{false};
};
