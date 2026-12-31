#ifndef GL_16_MAIL_SCREEN_H
#define GL_16_MAIL_SCREEN_H

#include "main/event_screen.h"
#include "gl_16/mail.h"

/* Computer with an e-mail about the pass codes */
class MailScreen : public EventScreen
{
public:
    const char** text;

    MailScreen(s32 type, s32* result);
    virtual ~MailScreen();
    virtual void Step();
};

#endif /* GL_16_MAIL_SCREEN_H */
