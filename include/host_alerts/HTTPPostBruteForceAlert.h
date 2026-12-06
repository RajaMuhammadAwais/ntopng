/*
 *
 * (C) 2026 - ntop.org
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 */

#ifndef _HTTP_POST_BRUTE_FORCE_ALERT_H_
#define _HTTP_POST_BRUTE_FORCE_ALERT_H_

#include "ntop_includes.h"

class HTTPPostBruteForceAlert : public HostAlert {
 private:
  std::string endpoint;
  u_int32_t requests;
  u_int32_t threshold;

  ndpi_serializer* getAlertJSON(ndpi_serializer* serializer);

 public:
  static HostAlertType getClassType() {
    return {host_alert_http_post_brute_force, alert_category_security};
  }

  HTTPPostBruteForceAlert(HostCheck* check, Host* host,
                          const std::string& _endpoint, u_int32_t _requests,
                          u_int32_t _threshold);
  ~HTTPPostBruteForceAlert() {};

  HostAlertType getAlertType() const { return getClassType(); }
  u_int8_t getAlertScore() const { return SCORE_LEVEL_WARNING; }
  void update(const std::string& _endpoint, u_int32_t _requests) {
    endpoint = _endpoint;
    requests = _requests;
  }
};

#endif /* _HTTP_POST_BRUTE_FORCE_ALERT_H_ */
