#include "main.h"


int hex_value(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
  if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
  return -1;
}

size_t url_decode(const char* in, char* out, size_t outp_cap) {
  size_t i = 0;
  size_t o = 0;
  while(in[i] != '\0' && o+1 < outp_cap) {
    if (in[i] == '%' && 
      isxdigit((unsigned char)in[i+1]) &&
      isxdigit((unsigned char)in[i+2])
    ) {
      int hi = hex_value(in[i+1]);
      int lo = hex_value(in[i+2]);
      out[o++] = (char)(hi << 4 | lo);
      i += 3;
    } 
    else if (in[i] == '+') {
      out[o++] = ' ';
      i += 1;
    }
    else {
      out[o++] = in[i++];
    }
  }

  out[o] = '\0';
  return o;
}

int parse_btid_hex(const char *hex, unsigned char out[20]) {
  for (size_t i = 0; i < 20; ++i) {
    int hi = hex_value(hex[i*2]);
    int lo = hex_value(hex[i*2+1]);
    if (hi < 0 || lo < 0) {
      return -1;
    } 
    out[i] = (unsigned char)((hi<<4)|lo);
  }
  return 0;
}

int parse_query_param(const char *key, const char *value, magnet_t *out) {
  if (strcmp(key, "xt") == 0) {
    const char *prefix = "urn:btid:";
    size_t prefix_len = strlen(prefix);
    if (strncmp(value, prefix, prefix_len) == 0) {
      const char *hash_str = value + prefix_len;
      if (strlen(hash_str) == 40) {
        if (parse_btid_hex(hash_str, out->info_hash) == 0) {
          out -> has_info_hash = 1;
        }
      }
    }
  }
  else if (strcmp(key, "dn") == 0) {
    url_decode(value, out->display_name, sizeof(out->display_name));
  }
  else if (strcmp(key, "tr") == 0) {
    if (out->tracker_count < MAGNET_MAX_TRACKERS) {
      url_decode(value, out->trackers[out->tracker_count], MAGNET_MAX_STR);
      out->tracker_count++;
    }
  }
  return 0;
}

int parse_magnet(const char *uri, magnet_t *out) {
  if (uri == NULL || out == NULL) {
    return -1;
  }

  memset(out, 0, sizeof(*out)); //?
  const char *prefix = "magnet:?";
  size_t prefix_len = strlen(prefix);
  if (strncmp(uri, prefix, prefix_len) != 0) {
    return -2;
  }
  const char* query = uri + prefix_len;
  char key[MAGNET_MAX_STR];
  char value[MAGNET_MAX_STR];
  size_t i = 0;
  while (query[i] != '\0') {
    size_t k = 0;
    size_t v = 0;
    while(query[i] != '\0' && query[i] != '=' && query[i] != '&') {
      if (k+1 < sizeof(key)) {
        key[k++] = query[i];
      }
      i++;
    }
    key[i] = '\0';
    if (query[i] == '=') {
      i+=1;
      while(query[i] != '\0' && query[i] != '&') {
        if (v+1 < sizeof(value)) {
          value[v++] = query[i];
        }
        i++;
      }
    }
    value[v] = '\0';
    if (k > 0) {
      parse_query_param(key, value, out);
    }
    if (query[i] == '&') {
      i++;
    }
  }
  if (!out->has_info_hash) {
    return -3;
  }
  return 0;
}





int main() {
  return 0;
}
