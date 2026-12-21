#ifndef CONFIG_H
#define CONFIG_H

#ifndef MIN_EFFICIENCY
#define MIN_EFFICIENCY 85.0f
#endif

#define PERCENT(part, total) \
    (((total) != 0.0f) ? ((part) * 100.0f / (total)) : 0.0f)

#endif
