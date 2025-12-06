#ifndef HELP_HANDLER_H
#define HELP_HANDLER_H

#include "../../adt/user/user.h"

/**
 * Menampilkan daftar perintah yang tersedia.
 * I.S. : Sembarang.
 * F.S. : Menampilkan daftar command ke layar berdasarkan status login currentUser.
 * - Jika currentUser == NULL: Tampilkan perintah dasar (Auth).
 * - Jika currentUser != NULL: Tampilkan seluruh perintah fitur utama.
 */
void HandleHelpCommand(User *currentUser);

#endif