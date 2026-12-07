---
title: "OAuth 2.0"
weight: 1
bookCollapseSection: false
draft: false
---
<!-- Copyright © 2026 Techunder (Guanhua Liu) | All Rights Reserved | https://techunder.tech | Email: techunder@163.com -->
<div class="page-title">OAuth 2.0</div>
<div class="page-info">
   <span class="organized-tag">整理</span>
  发布时间：2026-12-04 | 更新时间：2026-12-04
</div>
{{< katex />}}

> Full specification please refer to [RFC6749](https://www.rfc-editor.org/info/rfc6749/)

# Roles

- Resource Owner
- Client (application)
- Authorization Server
- Resource Server

# Workflow

> [!WARNING]
> Below is the workflow for the popular Authorization Code mode.

**Overall**: request Code → exchange Access Token → get User Info

## Client frontend requests Code

> Direction: Client frontend → Authorization Server

```bash
curl -sS -i -G https://github.com/login/oauth/authorize \
  --data-urlencode "response_type=code" \
  --data-urlencode "client_id=${CLIENT_ID}" \
  --data-urlencode "redirect_uri=https://ai.techunder.tech:8080/oauth/callback" \
  --data-urlencode "scope=read:user" \
  --data-urlencode "state=random_str"
```

- `scope`: authroization scope.
- `state`: a random string for preventing SCRF attack.

After running this bash script, you will find it redirects you to github login page, like this:

```
HTTP/2 302
location: https://github.com/login?client_id=${CLIENT_ID}&return_to=%2Flogin%2Foauth%2Fauthorize%3Fclient_id%3D${CLIENT_ID}%26redirect_uri%3Dhttps%253A%252F%252Fai.techunder.tech%253A8080%252Foauth%252Fcallback%26response_type%3Dcode%26scope%3Dread%253Auser%26state%3Drandom_str
```

Copy and paste the redirected location in the browser, login and authorize. 

It will redirect you to the callback url, with the generated code.

## Redirect to Client backend

> Direction: Client frontend → Client backend

```
HTTP/2 302
location: https://ai.techunder.tech:8080/oauth/callback?code=${CODE}&iss=https%3A%2F%2Fgithub.com%2Flogin%2Foauth&state=random_str
```

## Client backend requests access_token with Code

> Direction: Client backend → Authorization Server
```bash
curl -sS -X POST https://github.com/login/oauth/access_token \
  -H "Accept: application/json" \
  -H "Content-Type: application/x-www-form-urlencoded" \
  --data-urlencode "grant_type=authorization_code" \
  --data-urlencode "code=${CODE}" \
  --data-urlencode "client_id=${CLIENT_ID}" \
  --data-urlencode "client_secret=${CLIENT_SECRET}" \
  --data-urlencode "redirect_uri=https://ai.techunder.tech:8080/oauth/callback"
```

Response:
```json
{
    "access_token":"${ACCESS_TOKEN}",
    "token_type":"bearer",
    "scope":"read:user"
}
```

## Client backend requests user info with Access Token

> Direction: Client backend → Authorization Server

```bash
curl -sS https://api.github.com/user \
  -H "Authorization: Bearer ${ACCESS_TOKEN}" \
  -H "Accept: application/vnd.github+json" \
  -H "X-GitHub-Api-Version: 2022-11-28"
```

Response:
```json
{
  "login": "ga******",
  "id": 41******,
  "node_id": "MDQ6VXNlcj***",
  "avatar_url": "https://avatars.githubusercontent.com/u/41****?v=4",
  "gravatar_id": "",
  "url": "https://api.github.com/users/ga******",
  "html_url": "https://github.com/ga******",
  "followers_url": "https://api.github.com/users/ga******/followers",
  "following_url": "https://api.github.com/users/ga******/following{/other_user}",
  "gists_url": "https://api.github.com/users/ga******/gists{/gist_id}",
  "starred_url": "https://api.github.com/users/ga******/starred{/owner}{/repo}",
  "subscriptions_url": "https://api.github.com/users/ga******/subscriptions",
  "organizations_url": "https://api.github.com/users/ga******/orgs",
  "repos_url": "https://api.github.com/users/ga******/repos",
  "events_url": "https://api.github.com/users/ga******/events{/privacy}",
  "received_events_url": "https://api.github.com/users/ga******/received_events",
  "type": "User",
  "user_view_type": "private",
  "site_admin": false,
  "name": "Jo******",
  "company": null,
  "blog": "",
  "location": "Guang****, Guang****, China ",
  "email": "ga******@gmail.com",
  "hireable": null,
  "bio": null,
  "twitter_username": null,
  "notification_email": "ga******@gmail.com",
  "public_repos": 107,
  "public_gists": 1,
  "followers": 7,
  "following": 5,
  "created_at": "2013-04-09T07:15:56Z",
  "updated_at": "2026-10-09T01:26:59Z",
  "private_gists": 0,
  "total_private_repos": 0,
  "owned_private_repos": 0,
  "disk_usage": 44837,
  "collaborators": 0,
  "two_factor_authentication": true,
  "plan": {
    "name": "free",
    "space": 976562499,
    "collaborators": 0,
    "private_repos": 10000
  }
}
```

## Client backend refreshes Access Token

> Direction: Client backend → Authorization Server

Optional.
