/* Copyright (C) 2023 Nunuhara Cabbage <nunuhara@haniwa.technology>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see <http://gnu.org/licenses/>.
 */

#ifndef NULIB_VECTOR_H
#define NULIB_VECTOR_H

/*
 * Based on kvec.h (from klib).
 */

/* An example:

#include "nulib/vector.h"
int main() {
	vector_t(int) array;
	vector_init(array);
	vector_push(int, array, 10); // append
	vector_a(int, array, 20) = 5; // dynamic
	vector_A(array, 20) = 4; // static
	vector_destroy(array);
	return 0;
}

*/

#define vector_initializer {0}
#define define_vector_t(name, type) struct name { size_t n, m; type *a; }
#define vector_t(type) struct { size_t n, m; type *a; }
#define vector_init(v) ((v).n = (v).m = 0, (v).a = 0)
#define vector_destroy(v) free((v).a)
#define vector_A(v, i) ((v).a[(i)])
#define vector_pop(v) ((v).a[--(v).n])
#define vector_length(v) ((v).n)
#define vector_empty(v) (vector_length(v) == 0)
#define vector_capacity(v) ((v).m)

#define vector_set_capacity(type, v, s)  ((v).m = (s), (v).a = (type*)xrealloc((v).a, sizeof(type) * (v).m))

#define vector_copy(type, v1, v0) do { \
		if ((v1).m < (v0).n) kv_resize(type, v1, (v0).n); \
		(v1).n = (v0).n; \
		memcpy((v1).a, (v0).a, sizeof(type) * (v0).n); \
	} while (0)

#define vector_push(type, v, x) do { \
		if ((v).n == (v).m) { \
			(v).m = (v).m? (v).m<<1 : 2; \
			(v).a = (type*)xrealloc((v).a, sizeof(type) * (v).m); \
		} \
		(v).a[(v).n++] = (x); \
	} while (0)

#define vector_pushp(type, v) ((((v).n == (v).m)? \
			   ((v).m = ((v).m? (v).m<<1 : 2), \
				(v).a = (type*)xrealloc((v).a, sizeof(type) * (v).m), 0) \
			   : 0), ((v).a + ((v).n++)))

#define vector_a(type, v, i) (((v).m <= (size_t)(i)? \
			  ((v).m = (v).n = (i) + 1, kv_roundup32((v).m), \
			   (v).a = (type*)xrealloc((v).a, sizeof(type) * (v).m), 0) \
			  : (v).n <= (size_t)(i)? (v).n = (i) + 1 \
			  : 0), (v).a[(i)])

#define vector_set(type, v, i, val) (((v).m <= (size_t)(i)? \
			  ((v).m = (v).n = (i) + 1, kv_roundup32((v).m), \
			   (v).a = (type*)xrealloc((v).a, sizeof(type) * (v).m), 0) \
			  : (v).n <= (size_t)(i)? (v).n = (i) + 1 \
			  : 0), (v).a[(i)] = val)

#define vector_resize(t, v, n) \
	do { \
		vector_set_capacity(t, v, n); \
		vector_length(v) = n; \
	} while (0)

#define vector_delete(v, i) \
	do { \
		size_t __i = i; \
		memmove((v).a+__i, (v).a+__i+1, sizeof((v).a[0])*(vector_length(v)-(__i+1))); \
		(v).n--; \
	} while (0)

#define vector_foreach(var, vec) \
	for (__typeof__(var) *__i = (vec).a; ((size_t)(__i - (vec).a) < (vec).n) && (var = *__i, true); __i++)

#define vector_foreach_reverse(var, vec) \
	for (__typeof__(var) *__i = (vec).a + ((vec.n) - 1); (__i >= (vec).a) && (var = *__i, true); __i--)

#define vector_foreach_p(var, vec) \
	for (var = (vec).a; (size_t)(var - (vec).a) < (vec).n; var++)

#define vector_foreach_reverse_p(var, vec) \
	for (var = (vec).a + ((vec.n) - 1); var >= (vec).a; var--)

#endif // NULIB_VECTOR_H
