#include <stddef.h>
#include <string.h>
#include <ctype.h>


#define MAGNET_MAX_TRACKERS 16
#define MAGNET_MAX_STR      512


//========== utils
int hex_value(char c);
size_t url_decode(const char *in, char *out, size_t out_cap); // percentage to byte



//========== parse magnet
typedef struct {
  unsigned char info_hash[20];
  int has_info_hash;
  char display_name[MAGNET_MAX_STR];
  char trackers[MAGNET_MAX_TRACKERS][MAGNET_MAX_STR];
  size_t tracker_count;
} magnet_t;

int parse_btih_hex(const char *hex, unsigned char out[20]); // unique footprint
int parse_query_param(const char *key, const char *value, magnet_t *out);
int parse_magnet(const char *uri, magnet_t *out);





