# Database Schemas

## Category

| Column | Type                |
| ------ | ------------------- |
| id     | INTEGER PRIMARY KEY |
| name   | TEXT UNIQUE         |

## DocumentType

| Column      | Type                |
| ----------- | ------------------- |
| id          | INTEGER PRIMARY KEY |
| category_id | INTEGER             |
| name        | TEXT UNIQUE         |

## Person

| Column | Type                |
| ------ | ------------------- |
| id     | INTEGER PRIMARY KEY |
| name   | TEXT                |

## PersonAlias

| Column    | Type    |
| --------- | ------- |
| person_id | INTEGER |
| alias     | TEXT    |

## DocumentTypeAlias

## Document

| Column            | Type                |
| ----------------- | ------------------- |
| id                | INTEGER PRIMARY KEY |
| person_id         | INTEGER             |
| document_type_id  | INTEGER             |
| original_filename | TEXT                |
| stored_filename   | TEXT                |
| sha256            | TEXT UNIQUE         |
| imported_at       | TEXT                |
| notes             | TEXT                |
