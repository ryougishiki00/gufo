#ifndef GUFO_FAMILIES_QWEN_QWEN4EXP_ENGINE_PROVIDER_OPTIONS_HPP_
#define GUFO_FAMILIES_QWEN_QWEN4EXP_ENGINE_PROVIDER_OPTIONS_HPP_

#include <gufo/ext/options.hpp>

#include <string>

#include "engine.hpp"

namespace gufo::models::qwen4exp {

/// Parses `--kv-cache-type` from the provider options declared in
/// extension.json. An absent option keeps the default F16 cache.
inline bool ResolveKvCacheType(const ext::ParsedOptions& given,
                               KvCacheType* type, std::string* error_msg) {
  *type = KvCacheType::kF16;
  const auto* value = ext::FindOption<std::string>(given, "--kv-cache-type");
  if (value == nullptr || *value == "f16")
    return true;
  if (*value == "q8_0") {
    *type = KvCacheType::kQ8_0;
    return true;
  }
  if (error_msg != nullptr)
    *error_msg = "--kv-cache-type must be f16 or q8_0";
  return false;
}

}  // namespace gufo::models::qwen4exp

#endif
