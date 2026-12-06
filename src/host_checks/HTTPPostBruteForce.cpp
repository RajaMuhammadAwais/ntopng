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

#include <limits>

#include "ntop_includes.h"
#include "host_checks_includes.h"

/* ***************************************************** */

HTTPPostBruteForce::HTTPPostBruteForce()
    : HostCheck(ntopng_edition_community, false /* All interfaces */,
                false /* Don't exclude for nEdge */,
                false /* NOT only for nEdge */),
      threshold(45) {}

/* ***************************************************** */

void HTTPPostBruteForce::periodicUpdate(Host* h, HostAlert* engaged_alert) {
  if (h == NULL || h->getInterface() == NULL) return;

  std::string endpoint;
  u_int32_t requests = 0;
  time_t now = h->getInterface()->getTimeLastPktRcvd();

  if (!h->getMostFrequentHTTPPostURL(now, &endpoint, &requests) ||
      requests <= threshold)
    return;

  HTTPPostBruteForceAlert* alert =
      static_cast<HTTPPostBruteForceAlert*>(engaged_alert);
  if (alert == NULL) {
    alert = new (std::nothrow)
        HTTPPostBruteForceAlert(this, h, endpoint, requests, threshold);
  } else {
    alert->update(endpoint, requests);
  }

  if (alert != NULL) h->triggerAlert(alert);
}

/* ***************************************************** */

bool HTTPPostBruteForce::loadConfiguration(json_object* config) {
  json_object* json_threshold = NULL;

  HostCheck::loadConfiguration(config);

  if (json_object_object_get_ex(config, "threshold", &json_threshold)) {
    int64_t configured_threshold = json_object_get_int64(json_threshold);

    if (configured_threshold < 1 ||
        static_cast<uint64_t>(configured_threshold) >
            std::numeric_limits<u_int32_t>::max())
      return false;

    threshold = static_cast<u_int32_t>(configured_threshold);
  }

  return true;
}

/* ***************************************************** */
