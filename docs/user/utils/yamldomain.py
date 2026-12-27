# -*- coding: utf-8 -*-
"""
    The YAML domain: the sections and keywords of the input of niedoida.

    ``.. yml:section:: name:`` describes a section and ``.. yml:item::
    name:value`` a keyword.  A keyword belongs to the sections its description
    is nested in, and its full name is their names and its own, joined with
    dots: ``scf.method``, ``properties.electric.charge``.

    The roles ``:yml:item:`` and ``:yml:section:`` refer to them.  A reference
    is looked up in the section it is made from, then in the sections around
    it, and so on to the top level, so that inside ``td`` ``:yml:item:`type```
    is ``td.type``.  Elsewhere the last part of the name is enough if there is
    only one keyword of that name; otherwise the full name has to be given.
    A full name is displayed as in a one-line input, ``scf: method``.

    :copyright: Copyright 2007-2011 by the Sphinx team, see AUTHORS.
    :license: BSD, see LICENSE for details.
"""

import re

from sphinx import addnodes
from sphinx.domains import Domain, ObjType
from sphinx.locale import _
from sphinx.directives import ObjectDescription
from sphinx.roles import XRefRole
from sphinx.util import logging
from sphinx.util.nodes import make_id, make_refnode

logger = logging.getLogger(__name__)

item_sig_re = re.compile(r'(.+?):(.*)$')


def parse_signature(sig):
    """Parse the signature of an item or a section.

    Returns (name, arguments) string tuple.
    """
    sig = sig.strip()
    m = item_sig_re.match(sig)
    if not m:
        return (sig, '')
    name, args = m.groups()
    return (name.strip(), ': ' + args.strip())


class YAMLMarkup(ObjectDescription):
    """
    Description of generic YAML markup.
    """

    def handle_signature(self, sig, signode):
        name, args = parse_signature(sig)
        signode += addnodes.desc_name(name, name)
        if args:
            signode += addnodes.desc_addname(args, args)
        return '.'.join(self.env.ref_context.get('yml:sections', []) + [name])

    def add_target_and_index(self, name, sig, signode):
        node_id = make_id(self.env, self.state.document, self.objtype, name)
        signode['ids'].append(node_id)
        # the anchor without the sections, which older links use; that of a
        # name used more than once belongs to the first one
        short_id = self.objtype + '-' + name.rpartition('.')[2]
        if short_id not in self.state.document.ids and short_id != node_id:
            signode['ids'].append(short_id)
        self.state.document.note_explicit_target(signode)

        domain = self.env.get_domain('yml')
        domain.note_object(self.objtype, name, node_id, signode)

        self.indexnode['entries'].append(
            ('single', self.get_index_text(name), node_id, '', None))

    def get_index_text(self, name):
        sections, _dot, last = name.rpartition('.')
        if self.objtype == 'section':
            return _('%s (section)') % last
        if sections:
            return _('%s (keyword in %s)') % (last, sections)
        return _('%s (keyword)') % last


class YAMLItem(YAMLMarkup):
    """
    Description of a YAML item.
    """


class YAMLSection(YAMLMarkup):
    """
    Description of a YAML section.
    """

    def before_content(self):
        if self.names:
            self.env.ref_context.setdefault('yml:sections', []).append(
                self.names[-1].rpartition('.')[2])

    def after_content(self):
        if self.names:
            self.env.ref_context['yml:sections'].pop()


class YAMLXRefRole(XRefRole):
    def process_link(self, env, refnode, has_explicit_title, title, target):
        refnode['yml:sections'] = list(env.ref_context.get('yml:sections', []))
        if not has_explicit_title:
            title = title.replace('.', ': ')
        return title, target


class YAMLDomain(Domain):
    """YAML domain."""
    name = 'yml'
    label = 'YAML'
    data_version = 1

    object_types = {
        'item': ObjType(_('item'), 'item'),
        'section': ObjType(_('section'), 'section'),
    }
    directives = {
        'item': YAMLItem,
        'section': YAMLSection,
    }
    roles = {
        # warn_dangling: a reference to a keyword that is not described is an
        # error of the manual
        'item': YAMLXRefRole(warn_dangling=True),
        'section': YAMLXRefRole(warn_dangling=True),
    }
    dangling_warnings = {
        'item': 'unknown or ambiguous keyword: %(target)s',
        'section': 'unknown or ambiguous section: %(target)s',
    }
    initial_data = {
        'objects': {},  # (objtype, full name) -> docname, node id
    }

    @property
    def objects(self):
        return self.data['objects']

    def note_object(self, objtype, name, node_id, location):
        if (objtype, name) in self.objects:
            logger.warning('duplicate description of %s %s, other instance in %s',
                           objtype, name,
                           self.env.doc2path(self.objects[objtype, name][0]),
                           location=location)
        self.objects[objtype, name] = (self.env.docname, node_id)

    def clear_doc(self, docname):
        for key, (doc, _node_id) in list(self.objects.items()):
            if doc == docname:
                del self.objects[key]

    def merge_domaindata(self, docnames, otherdata):
        for key, (doc, node_id) in otherdata['objects'].items():
            if doc in docnames:
                self.objects[key] = (doc, node_id)

    def find_object(self, objtype, target, sections):
        """The full name of the object that `target` means in `sections`,
        None if there is none or more than one."""
        for n in range(len(sections), -1, -1):
            name = '.'.join(sections[:n] + [target])
            if (objtype, name) in self.objects:
                return name
        names = [name for (typ, name) in self.objects
                 if typ == objtype and name.endswith('.' + target)]
        return names[0] if len(names) == 1 else None

    def resolve_xref(self, env, fromdocname, builder, typ, target, node,
                     contnode):
        name = self.find_object(typ, target, node.get('yml:sections', []))
        if name is None:
            return None
        docname, node_id = self.objects[typ, name]
        return make_refnode(builder, fromdocname, docname, node_id, contnode,
                            name + ' ' + typ)

    def resolve_any_xref(self, env, fromdocname, builder, target, node,
                         contnode):
        results = []
        for typ in self.object_types:
            ref = self.resolve_xref(env, fromdocname, builder, typ, target,
                                    node, contnode)
            if ref is not None:
                results.append(('yml:' + typ, ref))
        return results

    def get_objects(self):
        for (typ, name), (docname, node_id) in self.objects.items():
            yield name, name, typ, docname, node_id, 1


def setup(sphinx):
    sphinx.add_domain(YAMLDomain)
    return {
        'parallel_read_safe': True,
        'parallel_write_safe': True,
    }
