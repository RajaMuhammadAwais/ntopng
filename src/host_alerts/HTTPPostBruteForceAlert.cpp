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

#include "host_alerts_includes.h"

/* ***************************************************** */

HTTPPostBruteForceAlert::HTTPPostBruteForceAlert(
    HostCheck* check, Host* host, const std::string& _endpoint,
    u_int32_t _requests, u_int32_t _threshold)
    : HostAlert(check, host, CLIENT_FULL_RISK_PERCENTAGE),
      endpoint(_endpoint),
      requests(_requests),
      threshold(_threshold) {
  setAttacker();
}

/* ***************************************************** */

ndpi_serializer* HTTPPostBruteForceAlert::getAlertJSON(
    ndpi_serializer* serializer) {
  if (serializer == NULL) return NULL;

  ndpi_serialize_string_string(serializer, "endpoint", endpoint.c_str());
  ndpi_serialize_string_uint64(serializer, "requests", requests);
  ndpi_serialize_string_uint64(serializer, "threshold", threshold);

  return serializer;
}

/* ***************************************************** */
