@ Shows the first text before the Fracture (and in the emerald target), and any
@ one of them after it. One to three extra texts.
	.macro interstellar_show_text type, text:req
	.ifb \type
	message \text
	.else
	msgbox \text, \type
	.endif
	.endm

	.macro interstellar_pick_text type, t0:req, t1:req, t2, t3
	goto_if_lt VAR_INTERSTELLAR_STATE, 4, .Lpick\@_0
	.ifnb \t3
	random 4
	goto_if_eq VAR_RESULT, 3, .Lpick\@_3
	.else
	.ifnb \t2
	random 3
	.else
	random 2
	.endif
	.endif
	goto_if_eq VAR_RESULT, 1, .Lpick\@_1
	.ifnb \t2
	goto_if_eq VAR_RESULT, 2, .Lpick\@_2
	.endif
.Lpick\@_0:
	interstellar_show_text \type, \t0
	goto .Lpick\@_end
.Lpick\@_1:
	interstellar_show_text \type, \t1
	goto .Lpick\@_end
	.ifnb \t2
.Lpick\@_2:
	interstellar_show_text \type, \t2
	goto .Lpick\@_end
	.endif
	.ifnb \t3
.Lpick\@_3:
	interstellar_show_text \type, \t3
	.endif
.Lpick\@_end:
	.endm

	.macro interstellar_msgbox_random type:req, t0:req, t1:req, t2, t3
	interstellar_pick_text \type, \t0, \t1, \t2, \t3
	.endm

	.macro interstellar_message_random t0:req, t1:req, t2, t3
	interstellar_pick_text , \t0, \t1, \t2, \t3
	.endm
