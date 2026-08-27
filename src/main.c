#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ens/config.h"
#include "ens/error.h"
#include "ens/simulator.h"

static bool hex_char_to_val(char c, uint8_t *val) {
    if (c >= '0' && c <= '9') {
        *val = (uint8_t)(c - '0');
        return true;
    }
    if (c >= 'a' && c <= 'f') {
        *val = (uint8_t)(c - 'a' + 10);
        return true;
    }
    if (c >= 'A' && c <= 'F') {
        *val = (uint8_t)(c - 'A' + 10);
        return true;
    }
    return false;
}

static bool hex_to_bytes(const char *hex, uint8_t *bytes, size_t *out_len, size_t max_len) {
    size_t hex_len = strlen(hex);
    if (hex_len % 2 != 0) {
        return false;
    }
    size_t byte_count = hex_len / 2;
    if (byte_count > max_len) {
        return false;
    }

    for (size_t i = 0; i < byte_count; i++) {
        uint8_t high = 0, low = 0;
        if (!hex_char_to_val(hex[i * 2], &high) || !hex_char_to_val(hex[i * 2 + 1], &low)) {
            return false;
        }
        bytes[i] = (uint8_t)((high << 4) | low);
    }
    *out_len = byte_count;
    return true;
}

static bool parse_json_line(const char *line, uint64_t *out_id, char *out_hex, size_t hex_max) {
    const char *id_ptr = strstr(line, "\"id\"");
    if (!id_ptr) {
        return false;
    }
    id_ptr = strchr(id_ptr, ':');
    if (!id_ptr) {
        return false;
    }
    id_ptr++;
    while (*id_ptr && (isspace((unsigned char)*id_ptr))) {
        id_ptr++;
    }
    *out_id = (uint64_t)strtoull(id_ptr, NULL, 10);

    const char *hex_ptr = strstr(line, "\"frame_hex\"");
    if (!hex_ptr) {
        return false;
    }
    hex_ptr = strchr(hex_ptr, ':');
    if (!hex_ptr) {
        return false;
    }
    hex_ptr = strchr(hex_ptr, '"');
    if (!hex_ptr) {
        return false;
    }
    hex_ptr++;
    const char *hex_end = strchr(hex_ptr, '"');
    if (!hex_end) {
        return false;
    }

    size_t len = (size_t)(hex_end - hex_ptr);
    if (len >= hex_max) {
        return false;
    }
    memcpy(out_hex, hex_ptr, len);
    out_hex[len] = '\0';

    return true;
}

static void print_json_result(FILE *out, const ens_frame_result_t *res) {
    fprintf(out, "{\"id\":%llu,\"seq\":%llu,\"result\":\"%s\",\"drop_reason\":\"%s\",\"destination\":\"%s\",\"ethertype\":\"%s\",",
            (unsigned long long)res->frame_id,
            (unsigned long long)res->seq,
            ens_status_to_string(res->status),
            ens_drop_reason_to_string(res->drop_reason),
            ens_dest_class_to_string(res->dest_class),
            ens_ethertype_class_to_string(res->ethertype_class));

    if (res->descriptor_index != SIZE_MAX) {
        fprintf(out, "\"descriptor\":%zu,", res->descriptor_index);
    } else {
        fprintf(out, "\"descriptor\":null,");
    }

    if (res->buffer_index != SIZE_MAX) {
        fprintf(out, "\"buffer\":%zu}\n", res->buffer_index);
    } else {
        fprintf(out, "\"buffer\":null}\n");
    }
}

static void print_human_result(FILE *out, const ens_frame_result_t *res, const uint8_t *frame_bytes) {
    fprintf(out, "FRAME %06llu\n", (unsigned long long)res->frame_id);
    fprintf(out, "  length        : %zu\n", res->frame_len);

    if (res->frame_len >= 12 && frame_bytes) {
        fprintf(out, "  dst           : %02X:%02X:%02X:%02X:%02X:%02X  [%s]\n",
                frame_bytes[0], frame_bytes[1], frame_bytes[2], frame_bytes[3], frame_bytes[4], frame_bytes[5],
                ens_dest_class_to_string(res->dest_class));
        fprintf(out, "  src           : %02X:%02X:%02X:%02X:%02X:%02X\n",
                frame_bytes[6], frame_bytes[7], frame_bytes[8], frame_bytes[9], frame_bytes[10], frame_bytes[11]);
    } else {
        fprintf(out, "  dst           : -  [%s]\n", ens_dest_class_to_string(res->dest_class));
        fprintf(out, "  src           : -\n");
    }

    fprintf(out, "  ethertype     : %s\n", ens_ethertype_class_to_string(res->ethertype_class));

    if (res->descriptor_index != SIZE_MAX) {
        fprintf(out, "  descriptor    : %zu\n", res->descriptor_index);
    } else {
        fprintf(out, "  descriptor    : -\n");
    }

    fprintf(out, "  result        : %s\n", ens_status_to_string(res->status));
    fprintf(out, "  drop_reason   : %s\n\n", ens_drop_reason_to_string(res->drop_reason));
}

static void print_summary(FILE *out, const ens_simulator_t *sim) {
    ens_stats_t stats;
    ens_simulator_get_stats(sim, &stats);

    fprintf(out, "\nRUN SUMMARY\n");
    fprintf(out, "-----------\n");
    fprintf(out, "frames injected        %llu\n", (unsigned long long)stats.frames_injected);
    fprintf(out, "frames accepted        %llu\n", (unsigned long long)stats.frames_accepted);
    fprintf(out, "frames dropped         %llu\n\n", (unsigned long long)stats.frames_dropped);

    fprintf(out, "drop reasons\n");
    fprintf(out, "  frame too short            %llu\n", (unsigned long long)stats.frames_malformed);
    fprintf(out, "  descriptor unavailable     %llu\n", (unsigned long long)stats.descriptor_exhaustion);
    fprintf(out, "  buffer unavailable         %llu\n", (unsigned long long)stats.buffer_exhaustion);
    fprintf(out, "  foreign unicast            %llu\n", (unsigned long long)stats.frames_foreign_unicast);
    fprintf(out, "  queue full                 %llu\n\n", (unsigned long long)stats.queue_overflow);

    fprintf(out, "resource state\n");
    fprintf(out, "  descriptors free           %zu / %zu\n", ens_ring_available_count(&sim->ring), sim->config.descriptor_count);
    fprintf(out, "  buffers free               %zu / %zu\n\n", ens_buffer_pool_available_count(&sim->buffer_pool), sim->config.buffer_count);

    fprintf(out, "invariant\n");
    fprintf(out, "  injected == accepted + dropped   %s\n", ens_stats_validate_invariant(&stats) ? "PASS" : "FAIL");
}

int main(int argc, char *const argv[]) {
    bool human_mode = false;
    bool summary_mode = false;
    const char *input_file = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--human") == 0 || strcmp(argv[i], "-h") == 0) {
            human_mode = true;
        } else if (strcmp(argv[i], "--summary") == 0 || strcmp(argv[i], "-s") == 0) {
            summary_mode = true;
        } else if (strcmp(argv[i], "--file") == 0 || strcmp(argv[i], "-f") == 0) {
            if (i + 1 < argc) {
                input_file = argv[++i];
            }
        }
    }

    ens_simulator_t sim;
    ens_result_t res = ens_simulator_init(&sim, NULL);
    if (res != ENS_OK) {
        fprintf(stderr, "Error: simulator initialization failed: %s\n", ens_result_to_string(res));
        return EXIT_FAILURE;
    }

    FILE *in_stream = stdin;
    if (input_file) {
        in_stream = fopen(input_file, "r");
        if (!in_stream) {
            fprintf(stderr, "Error: cannot open input file '%s'\n", input_file);
            return EXIT_FAILURE;
        }
    }

    char line_buf[4096];
    uint8_t frame_bytes[4096];

    while (fgets(line_buf, sizeof(line_buf), in_stream)) {
        if (line_buf[0] == '\0' || line_buf[0] == '\n' || line_buf[0] == '#') {
            continue;
        }

        uint64_t frame_id = 0;
        char hex_buf[4096] = {0};

        if (!parse_json_line(line_buf, &frame_id, hex_buf, sizeof(hex_buf))) {
            fprintf(stderr, "Error: failed to parse JSON line: %s", line_buf);
            continue;
        }

        size_t frame_len = 0;
        if (!hex_to_bytes(hex_buf, frame_bytes, &frame_len, sizeof(frame_bytes))) {
            fprintf(stderr, "Error: invalid hex payload for frame ID %llu\n", (unsigned long long)frame_id);
            continue;
        }

        ens_frame_result_t frame_res;
        ens_simulator_inject(&sim, frame_id, frame_bytes, frame_len, &frame_res);

        if (human_mode) {
            print_human_result(stdout, &frame_res, frame_bytes);
        } else {
            print_json_result(stdout, &frame_res);
        }
    }

    if (input_file && in_stream != stdin) {
        fclose(in_stream);
    }

    if (summary_mode) {
        print_summary(stdout, &sim);
    }

    return EXIT_SUCCESS;
}
