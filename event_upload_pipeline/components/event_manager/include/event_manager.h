#ifndef EVENT_MANAGER_H
#define EVENT_MANAGER_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Inicializa o gerenciador de eventos
 */
void event_manager_init(void);

/**
 * @brief Gera um event_id no formato:
 *        Event_DD_MM_YYYY_HH_MM_SS
 *
 * @param out Buffer de saída
 * @param max_len Tamanho do buffer
 */
void event_manager_generate_id(char *out, int max_len);

/**
 * @brief Monta o caminho completo do vídeo baseado no event_id
 *
 * @param event_id ID do evento
 * @param out_path Buffer de saída
 * @param max_len Tamanho do buffer
 */
void event_manager_build_video_path(const char *event_id,
                                    char *out_path,
                                    int max_len);

/**
 * @brief Verifica se o evento já foi enviado
 *
 * @param event_id ID do evento
 * @return true se já foi enviado
 */
bool event_manager_already_sent(const char *event_id);

/**
 * @brief Marca evento como enviado
 *
 * @param event_id ID do evento
 */
void event_manager_mark_sent(const char *event_id);

#ifdef __cplusplus
}
#endif

#endif