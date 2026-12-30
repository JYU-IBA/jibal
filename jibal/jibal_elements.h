/*
    Jyväskylä Ion Beam Analysis Library (JIBAL)
    Copyright (C) 2020-2022 Jaakko Julin <jaakko.julin@jyu.fi>

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef JIBAL_ELEMENTS_H
#define JIBAL_ELEMENTS_H

#include <jibal_isotopes.h>

typedef char element_name[JIBAL_ISOTOPE_NAME_LENGTH];

typedef struct {
    element_name name; /* by default something like "Si", but "natSi", "28Si" are valid names too after jibal_element_copy() */
    int Z;
    size_t n_isotopes;
    const jibal_isotope **isotopes; /* Array of length n_isotopes, contents are pointers to isotopes */
    double *concs; /* This is NULL in "elements" table, but when used by jibal_material the concentrations of isotopes goes in an array here. */
    double avg_mass; /* Average mass */
} jibal_element;

jibal_element *jibal_elements_populate(const jibal_isotope *isotopes);
int jibal_elements_Zmax(const jibal_element *elements);
void jibal_element_free(jibal_element *element);
void jibal_elements_free(jibal_element *elements); /* Used to free array created by jibal_elements_populate() */
const jibal_element *jibal_element_find(const jibal_element *elements, const char *name);
size_t jibal_element_number_of_isotopes(const jibal_element *element, double abundance_threshold);
jibal_element *jibal_element_copy(const jibal_element *element, int A); /* Create a copy of a single element, either with all known isotopes (A=-1), naturally abundant isotopes (A=0) or a single isotope (A = mass number) */
void jibal_element_normalize(jibal_element *element);
const char *jibal_element_name(const jibal_element *elements, int Z);

#endif /* JIBAL_ELEMENTS_H */
