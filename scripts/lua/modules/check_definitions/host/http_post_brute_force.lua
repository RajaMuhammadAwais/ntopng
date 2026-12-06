--
-- (C) 2026 - ntop.org
--

local checks = require("checks")
local alert_consts = require("alert_consts")
local host_alert_keys = require "host_alert_keys"

local http_post_brute_force = {
   category = checks.check_categories.security,
   severity = alert_consts.get_printable_severities().error,

   default_enabled = false,
   alert_id = host_alert_keys.host_alert_http_post_brute_force,

   default_value = {
      operator = "gt",
      threshold = 45,
   },

   gui = {
      i18n_title = "entity_thresholds.http_post_brute_force_title",
      i18n_description = "entity_thresholds.http_post_brute_force_description",
      i18n_field_unit = checks.field_units.requests_min,
      input_builder = "threshold_cross",
      field_max = 1000000,
      field_min = 1,
      field_operator = "gt",
   }
}

return http_post_brute_force
