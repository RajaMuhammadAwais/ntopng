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

#ifndef _HTTP_POST_BRUTE_FORCE_H_
#define _HTTP_POST_BRUTE_FORCE_H_

#include "ntop_includes.h"

class HTTPPostBruteForce : public HostCheck {
 private:
  u_int32_t threshold;

 public:
  HTTPPostBruteForce();
  ~HTTPPostBruteForce() {};

  void periodicUpdate(Host* h, HostAlert* engaged_alert);
  bool loadConfiguration(json_object* config);

  HostCheckID getID() const { return host_check_http_post_brute_force; }
  std::string getName() const { return std::string("http_post_brute_force"); }
};

#endif /* _HTTP_POST_BRUTE_FORCE_H_ */
